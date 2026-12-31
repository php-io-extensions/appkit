<?php

declare(strict_types=1);

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
});

/** A navigation delegate that sets $finished to the navigation that ended, and throws WebKit's own error when one fails. */
function navigationDelegate(mixed &$finished): ObjCDelegate
{
    $delegate = new ObjCDelegate('WKNavigationDelegate');
    $delegate->on('webView:didFinishNavigation:', function (WKWebView $web, ?NSObject $navigation) use (&$finished): void {
        $finished = $navigation;
    });
    foreach (['webView:didFailProvisionalNavigation:withError:', 'webView:didFailNavigation:withError:'] as $failure) {
        $delegate->on($failure, function (WKWebView $web, ?NSObject $navigation, NSError $error): never {
            throw new RuntimeException('WebKit could not load the page: '.$error->localizedDescription());
        });
    }

    return $delegate;
}

it('loads HTML with a base URL, reports the finish to its navigation delegate, and reads title and URL', function (): void {
    $window = newWindow(320, 200);
    $view = WKWebView::initWithFrameConfiguration(new NSRect(0, 0, 320, 200), WKWebViewConfiguration::init());
    $window->setContentView($view);
    $finished = null;
    $delegate = navigationDelegate($finished);
    $view->setNavigationDelegate($delegate);

    $navigation = $view->loadHTMLStringBaseURL('<title>Hello</title><p>hi</p>', NSURL::URLWithString('https://example.test/page'));
    // WebKit can update the title a run-loop pass after it reports the finish.
    pumpUntil($this->app, function () use (&$finished, $view): bool {
        return ! is_null($finished) && $view->title() !== '';
    });

    expect($navigation)->toBeInstanceOf(WKNavigation::class)
        ->and($finished)->toBe($navigation)
        ->and($view->title())->toBe('Hello')
        ->and($view->URL()?->absoluteString())->toBe('https://example.test/page')
        ->and($view->isLoading())->toBeFalse()
        ->and($view->canGoBack())->toBeFalse()
        ->and($view->canGoForward())->toBeFalse();

    $view->stopLoading();
    $view->setNavigationDelegate(null);
    $window->close();
});

it('reports a request it cannot load to its navigation delegate', function (): void {
    $view = WKWebView::initWithFrameConfiguration(new NSRect(0, 0, 64, 64), WKWebViewConfiguration::init());
    $failed = null;
    $delegate = new ObjCDelegate('WKNavigationDelegate');
    $delegate->on('webView:didFailProvisionalNavigation:withError:', function (WKWebView $web, ?NSObject $navigation, NSError $error) use (&$failed): void {
        $failed = $error;
    });
    $view->setNavigationDelegate($delegate);
    $request = NSURLRequest::requestWithURL(NSURL::URLWithString('file:///nonexistent/stargazer-webkit-test.html'));

    expect($request->URL()?->absoluteString())->toBe('file:///nonexistent/stargazer-webkit-test.html');
    $view->loadRequest($request);
    pumpUntil($this->app, function () use (&$failed): bool {
        return $failed !== null;
    });

    expect($failed)->toBeInstanceOf(NSError::class)
        ->and($failed->localizedDescription())->not->toBe('');
    $view->setNavigationDelegate(null);
});

it('keeps user scripts and a configuration takes its content controller', function (): void {
    $script = WKUserScript::initWithSourceInjectionTimeForMainFrameOnly('window.ran = 1;', WKUserScriptInjectionTime::AT_DOCUMENT_END, true);
    $controller = WKUserContentController::init();
    $configuration = WKWebViewConfiguration::init();

    $controller->addUserScript($script);
    $configuration->setUserContentController($controller);

    expect($script->source())->toBe('window.ran = 1;')
        ->and($script->injectionTime())->toBe(WKUserScriptInjectionTime::AT_DOCUMENT_END)
        ->and($script->isForMainFrameOnly())->toBeTrue()
        ->and($controller->userScripts())->toHaveCount(1)
        ->and($controller->userScripts()[0]->source())->toBe('window.ran = 1;')
        ->and($configuration->userContentController()->pointer())->toBe($controller->pointer());

    $controller->removeAllUserScripts();
    expect($controller->userScripts())->toBe([]);
});

it('hands a page\'s posted message to its script message handler, body, name and web view', function (): void {
    $configuration = WKWebViewConfiguration::init();
    $controller = $configuration->userContentController();
    $controller->addUserScript(WKUserScript::initWithSourceInjectionTimeForMainFrameOnly(
        'window.webkit.messageHandlers.probe.postMessage(JSON.stringify({kind: "ready", at: 2.5})); window.webkit.messageHandlers.probe.postMessage(2.5);',
        WKUserScriptInjectionTime::AT_DOCUMENT_END,
        true,
    ));
    $messages = [];
    $handler = new ObjCDelegate('WKScriptMessageHandler');
    $handler->on('userContentController:didReceiveScriptMessage:', function (WKUserContentController $from, WKScriptMessage $message) use (&$messages): void {
        $messages[] = [$message->name(), $message->body(), $message->webView()];
    });
    $controller->addScriptMessageHandlerName($handler, 'probe');
    $view = WKWebView::initWithFrameConfiguration(new NSRect(0, 0, 64, 64), $configuration);
    $finished = null;
    $delegate = navigationDelegate($finished);
    $view->setNavigationDelegate($delegate);

    $view->loadHTMLStringBaseURL('<p>hi</p>', NSURL::URLWithString('https://example.test/'));
    pumpUntil($this->app, function () use (&$messages): bool {
        return count($messages) >= 2;
    });

    expect($messages)->toHaveCount(2)
        ->and($messages[0][0])->toBe('probe')
        ->and($messages[0][1])->toBe('{"kind":"ready","at":2.5}')
        ->and($messages[0][2]?->pointer())->toBe($view->pointer())
        ->and($messages[1][1])->toBe(2.5);

    $controller->removeScriptMessageHandlerForName('probe');
});

it('evaluates JavaScript in the page and hands the result or the error to the completion handler', function (): void {
    $view = WKWebView::initWithFrameConfiguration(new NSRect(0, 0, 64, 64), WKWebViewConfiguration::init());
    $finished = null;
    $delegate = navigationDelegate($finished);
    $view->setNavigationDelegate($delegate);
    $view->loadHTMLStringBaseURL('<p id="p">hi</p>', NSURL::URLWithString('https://example.test/'));
    pumpUntil($this->app, function () use (&$finished): bool {
        return ! is_null($finished);
    });

    $results = [];
    $view->evaluateJavaScriptCompletionHandler('document.getElementById("p").textContent + " there"', function (mixed $result, ?NSError $error) use (&$results): void {
        $results['text'] = [$result, $error];
    });
    $view->evaluateJavaScriptCompletionHandler('no.such.thing', function (mixed $result, ?NSError $error) use (&$results): void {
        $results['error'] = [$result, $error];
    });
    $view->evaluateJavaScriptCompletionHandler('window.quiet = 1', null);
    pumpUntil($this->app, function () use (&$results): bool {
        return count($results) === 2;
    });

    expect($results['text'])->toBe(['hi there', null])
        ->and($results['error'][1])->toBeInstanceOf(NSError::class);
    $view->setNavigationDelegate(null);
});

it('loads a file with read access to its folder', function (): void {
    $folder = sys_get_temp_dir().'/appkit-webkit-'.getmypid();
    @mkdir($folder);
    file_put_contents("{$folder}/page.html", '<title>File page</title><script src="other.js"></script>');
    file_put_contents("{$folder}/other.js", 'document.title = "Read " + document.title;');
    $view = WKWebView::initWithFrameConfiguration(new NSRect(0, 0, 64, 64), WKWebViewConfiguration::init());
    $finished = null;
    $delegate = navigationDelegate($finished);
    $view->setNavigationDelegate($delegate);

    $navigation = $view->loadFileURLAllowingReadAccessToURL(NSURL::fileURLWithPath("{$folder}/page.html"), NSURL::fileURLWithPath($folder));
    // The title the script sets reaches the view in a message of its own, which can follow the one that ends the navigation.
    pumpUntil($this->app, function () use (&$finished, $view): bool {
        return ! is_null($finished) && $view->title() === 'Read File page';
    });

    expect($navigation)->toBeInstanceOf(WKNavigation::class)
        ->and($view->title())->toBe('Read File page');
    $view->setNavigationDelegate(null);
    unlink("{$folder}/page.html");
    unlink("{$folder}/other.js");
    rmdir($folder);
});
