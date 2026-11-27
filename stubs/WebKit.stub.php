<?php

/** @generate-class-entries */

/**
 * NSURLRequest.h:220 +requestWithURL:
 *
 * @not-serializable
 */
class NSURLRequest extends NSObject
{
    public static function requestWithURL(NSURL $URL): static {}

    public function URL(): ?NSURL {}
}

/**
 * A navigation WebKit started; opaque, the same object a WKNavigationDelegate method receives.
 *
 * @not-serializable
 */
class WKNavigation extends NSObject
{
}

/**
 * WKWebViewConfiguration.h:102
 *
 * @not-serializable
 */
class WKWebViewConfiguration extends NSObject
{
    /** [[<called class> alloc] init] */
    public static function init(): static {}

    /** WKWebViewConfiguration.h:118 */
    public function userContentController(): WKUserContentController {}

    /** WKWebViewConfiguration.h:118 */
    public function setUserContentController(WKUserContentController $userContentController): void {}
}

/** WKUserScript.h:38 */
enum WKUserScriptInjectionTime: int
{
    case AT_DOCUMENT_START = 0;
    case AT_DOCUMENT_END = 1;
}

/**
 * WKUserScript.h: a script WebKit injects into each page a web view loads.
 *
 * @not-serializable
 */
class WKUserScript extends NSObject
{
    /** WKUserScript.h:64 [[<called class> alloc] initWithSource:injectionTime:forMainFrameOnly:] */
    public static function initWithSourceInjectionTimeForMainFrameOnly(string $source, WKUserScriptInjectionTime $injectionTime, bool $forMainFrameOnly): static {}

    /** WKUserScript.h:50 */
    public function source(): string {}

    /** WKUserScript.h:53 */
    public function injectionTime(): WKUserScriptInjectionTime {}

    /** WKUserScript.h:56 */
    public function isForMainFrameOnly(): bool {}
}

/**
 * WKUserContentController.h: the user scripts and script message handlers of the web views
 * made with one configuration. A page posts to a handler with
 * window.webkit.messageHandlers.<name>.postMessage(body); the handler is an object that
 * answers WKScriptMessageHandler (an ObjCDelegate for the protocol), which the controller
 * holds strongly until removeScriptMessageHandlerForName().
 *
 * @not-serializable
 */
class WKUserContentController extends NSObject
{
    /** [[<called class> alloc] init] */
    public static function init(): static {}

    /** WKUserContentController.h:50 */
    public function userScripts(): array {}

    /** WKUserContentController.h:55 */
    public function addUserScript(WKUserScript $userScript): void {}

    /** WKUserContentController.h:59 */
    public function removeAllUserScripts(): void {}

    /** WKUserContentController.h:107 */
    public function addScriptMessageHandlerName(NSObject $scriptMessageHandler, string $name): void {}

    /** WKUserContentController.h:120 */
    public function removeScriptMessageHandlerForName(string $name): void {}
}

/**
 * WKScriptMessage.h: what a page posted, handed to
 * userContentController:didReceiveScriptMessage:.
 *
 * @not-serializable
 */
class WKScriptMessage extends NSObject
{
    /** WKScriptMessage.h:47: the posted value as Foundation holds it (string, number, array, dictionary, null) */
    public function body(): mixed {}

    /** WKScriptMessage.h:50 */
    public function webView(): ?WKWebView {}

    /** WKScriptMessage.h:57 */
    public function name(): string {}
}

/**
 * WKWebView.h. Navigation reports go to a WKNavigationDelegate: an ObjCDelegate for the
 * protocol, set with setNavigationDelegate (weak in WebKit: keep it).
 *
 * @not-serializable
 */
class WKWebView extends NSView
{
    /** WKWebView.h:114 [[<called class> alloc] initWithFrame:configuration:] */
    public static function initWithFrameConfiguration(NSRect $frame, WKWebViewConfiguration $configuration): static {}

    /** WKWebView.h:94 */
    public function setNavigationDelegate(?NSObject $navigationDelegate): void {}

    /** WKWebView.h:122 */
    public function loadRequest(NSURLRequest $request): ?WKNavigation {}

    /** WKWebView.h:131: the page may read every file under $readAccessURL */
    public function loadFileURLAllowingReadAccessToURL(NSURL $URL, NSURL $readAccessURL): ?WKNavigation {}

    /** WKWebView.h:138 */
    public function loadHTMLStringBaseURL(string $string, ?NSURL $baseURL): ?WKNavigation {}

    /**
     * WKWebView.h:254
     *
     * @param Closure|null $completionHandler called on the main thread as
     *     $completionHandler(mixed $result, ?NSError $error) once the script has run
     */
    public function evaluateJavaScriptCompletionHandler(string $javaScriptString, ?Closure $completionHandler): void {}

    /** WKWebView.h:163 */
    public function title(): ?string {}

    /** WKWebView.h:171 */
    public function URL(): ?NSURL {}

    /** WKWebView.h:178 */
    public function isLoading(): bool {}

    /** WKWebView.h:209 */
    public function canGoBack(): bool {}

    /** WKWebView.h:217 */
    public function canGoForward(): bool {}

    /** WKWebView.h:223 */
    public function goBack(): ?WKNavigation {}

    /** WKWebView.h:229 */
    public function goForward(): ?WKNavigation {}

    /** WKWebView.h:234 */
    public function reload(): ?WKNavigation {}

    /** WKWebView.h:244 */
    public function stopLoading(): void {}
}
