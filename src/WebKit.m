#include "runtime.h"
#include "controls.h"
#include "zend_closures.h"

#import <WebKit/WebKit.h>

#include "../stubs/WebKit_arginfo.h"

void appkit_register_WebKit(void)
{
	APPKIT_MAP(NSURLRequest, appkit_ce_NSObject);
	APPKIT_MAP(WKNavigation, appkit_ce_NSObject);
	APPKIT_MAP(WKWebViewConfiguration, appkit_ce_NSObject);
	APPKIT_MAP(WKWebView, appkit_ce_NSView);
	appkit_ce_WKUserScriptInjectionTime = register_class_WKUserScriptInjectionTime();
	APPKIT_MAP(WKUserScript, appkit_ce_NSObject);
	APPKIT_MAP(WKUserContentController, appkit_ce_NSObject);
	APPKIT_MAP(WKScriptMessage, appkit_ce_NSObject);
}

_Static_assert(WKUserScriptInjectionTimeAtDocumentStart == 0, "WKUserScriptInjectionTime.AT_DOCUMENT_START");
_Static_assert(WKUserScriptInjectionTimeAtDocumentEnd == 1, "WKUserScriptInjectionTime.AT_DOCUMENT_END");

/* NSURLRequest */
ANY_METHOD(NSURLRequest, requestWithURL, PARSE_OBJ(appkit_ce_NSURL), appkit_box_objc(return_value, [CALLED requestWithURL:(NSURL *) APPKIT_ID(v)]);)
ANY_OBJ_GET(NSURLRequest, NSURLRequest, URL, URL)

/* WKWebViewConfiguration */
ZEND_METHOD(WKWebViewConfiguration, init)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		WKWebViewConfiguration *configuration = [[CALLED alloc] init];
		appkit_box_objc(return_value, configuration);
		[configuration release];
	APPKIT_END
}

ANY_OBJ_GET(WKWebViewConfiguration, WKWebViewConfiguration, userContentController, userContentController)
ANY_OBJ_SET(WKWebViewConfiguration, WKWebViewConfiguration, setUserContentController, setUserContentController, appkit_ce_WKUserContentController, WKUserContentController *)

/* WKUserScript */
ZEND_METHOD(WKUserScript, initWithSourceInjectionTimeForMainFrameOnly)
{
	zend_string *source;
	zend_object *time;
	bool main_frame_only;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(source)
		Z_PARAM_OBJ_OF_CLASS(time, appkit_ce_WKUserScriptInjectionTime)
		Z_PARAM_BOOL(main_frame_only)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		WKUserScript *script = [[CALLED alloc] initWithSource:appkit_nsstring(source) injectionTime:(WKUserScriptInjectionTime) appkit_enum_value(time, 0) forMainFrameOnly:main_frame_only];
		appkit_box_objc(return_value, script);
		[script release];
	APPKIT_END
}

ANY_STR_GET(WKUserScript, WKUserScript, source, source)
ANY_ENUM_GET(WKUserScript, WKUserScript, injectionTime, injectionTime, appkit_ce_WKUserScriptInjectionTime, false)
ANY_BOOL_GET(WKUserScript, WKUserScript, isForMainFrameOnly, isForMainFrameOnly)

/* WKUserContentController */
ZEND_METHOD(WKUserContentController, init)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		WKUserContentController *controller = [[CALLED alloc] init];
		appkit_box_objc(return_value, controller);
		[controller release];
	APPKIT_END
}

ZEND_METHOD(WKUserContentController, userScripts)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		array_init(return_value);
		for (WKUserScript *script in [SELF(WKUserContentController) userScripts]) {
			zval boxed;
			appkit_box_objc(&boxed, script);
			add_next_index_zval(return_value, &boxed);
		}
	APPKIT_END
}

ANY_OBJ_SET(WKUserContentController, WKUserContentController, addUserScript, addUserScript, appkit_ce_WKUserScript, WKUserScript *)
ANY_VOID_METHOD(WKUserContentController, WKUserContentController, removeAllUserScripts, removeAllUserScripts)

ZEND_METHOD(WKUserContentController, addScriptMessageHandlerName)
{
	zend_object *handler;
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(handler, appkit_ce_NSObject)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		[SELF(WKUserContentController) addScriptMessageHandler:(id<WKScriptMessageHandler>) APPKIT_ID(handler) name:appkit_nsstring(name)];
	APPKIT_END
}

ANY_METHOD(WKUserContentController, removeScriptMessageHandlerForName, PARSE_STR, [SELF(WKUserContentController) removeScriptMessageHandlerForName:appkit_nsstring(v)];)

/* WKScriptMessage */
ANY_METHOD(WKScriptMessage, body, PARSE_NONE, appkit_zval_from_id(return_value, [SELF(WKScriptMessage) body]);)
ANY_OBJ_GET(WKScriptMessage, WKScriptMessage, webView, webView)
ANY_STR_GET(WKScriptMessage, WKScriptMessage, name, name)

/* WKWebView */
ZEND_METHOD(WKWebView, initWithFrameConfiguration)
{
	zend_object *frame, *configuration;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(frame, appkit_ce_NSRect)
		Z_PARAM_OBJ_OF_CLASS(configuration, appkit_ce_WKWebViewConfiguration)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-wkwebview-init-with-frame-configuration */
	if (!appkit_rect_from(frame, 1, &rect)) {
		RETURN_THROWS();
	}

	APPKIT_BEGIN
		WKWebView *view = [[(Class) appkit_called_class(execute_data) alloc] initWithFrame:rect configuration:(WKWebViewConfiguration *) APPKIT_ID(configuration)];
		appkit_box_objc(return_value, view);
		[view release];
	APPKIT_END
}

OBJ_SET_OR_NULL(WKWebView, WKWebView, setNavigationDelegate, setNavigationDelegate, appkit_ce_NSObject, id<WKNavigationDelegate>) /* binding:main-thread-wkwebview-set-navigation-delegate */
METHOD(WKWebView, loadRequest, PARSE_OBJ(appkit_ce_NSURLRequest), appkit_box_objc(return_value, [SELF(WKWebView) loadRequest:(NSURLRequest *) APPKIT_ID(v)]);) /* binding:main-thread-wkwebview-load-request */

ZEND_METHOD(WKWebView, loadHTMLStringBaseURL)
{
	zend_string *string;
	zend_object *base = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(string)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(base, appkit_ce_NSURL)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-wkwebview-load-html-string-base-url */

	APPKIT_BEGIN
		appkit_box_objc(return_value, [SELF(WKWebView) loadHTMLString:appkit_nsstring(string) baseURL:(NSURL *) OPTIONAL_ID(base)]);
	APPKIT_END
}

ZEND_METHOD(WKWebView, loadFileURLAllowingReadAccessToURL)
{
	zend_object *url, *access;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(url, appkit_ce_NSURL)
		Z_PARAM_OBJ_OF_CLASS(access, appkit_ce_NSURL)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-wkwebview-load-file-url-allowing-read-access-to-url */

	APPKIT_BEGIN
		appkit_box_objc(return_value, [SELF(WKWebView) loadFileURL:(NSURL *) APPKIT_ID(url) allowingReadAccessToURL:(NSURL *) APPKIT_ID(access)]);
	APPKIT_END
}

/* The completion handler is a callout the block holds for its lifetime, as NSWindow's sheet handler is. */
ZEND_METHOD(WKWebView, evaluateJavaScriptCompletionHandler)
{
	zend_string *script;
	zend_object *handler = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(script)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(handler, zend_ce_closure)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-wkwebview-evaluate-java-script-completion-handler */

	APPKIT_BEGIN
		if (handler == NULL) {
			[SELF(WKWebView) evaluateJavaScript:appkit_nsstring(script) completionHandler:nil];
		} else {
			zval callable;
			ZVAL_OBJ(&callable, handler);
			PHPAppKitBlockCallout *holder = [[[PHPAppKitBlockCallout alloc] init] autorelease];
			holder->callout = appkit_callout_new(&callable, NULL);
			appkit_callout_retain(holder->callout);

			[SELF(WKWebView) evaluateJavaScript:appkit_nsstring(script) completionHandler:^(id result, NSError *error) {
				if (appkit_callout_can_enter(holder->callout)) {
					zval argv[2];
					appkit_zval_from_id(&argv[0], result);
					if (error == nil) {
						ZVAL_NULL(&argv[1]);
					} else {
						appkit_box_objc(&argv[1], error);
					}
					appkit_callout_invoke(holder->callout, 2, argv);
					zval_ptr_dtor(&argv[0]);
					zval_ptr_dtor(&argv[1]);
				}
			}];
		}
	APPKIT_END
}

STR_GET_OR_NULL(WKWebView, WKWebView, title, title) /* binding:main-thread-wkwebview-title */
OBJ_GET(WKWebView, WKWebView, URL, URL) /* binding:main-thread-wkwebview-url */
BOOL_GET(WKWebView, WKWebView, isLoading, isLoading) /* binding:main-thread-wkwebview-is-loading */
BOOL_GET(WKWebView, WKWebView, canGoBack, canGoBack) /* binding:main-thread-wkwebview-can-go-back */
BOOL_GET(WKWebView, WKWebView, canGoForward, canGoForward) /* binding:main-thread-wkwebview-can-go-forward */
OBJ_GET(WKWebView, WKWebView, goBack, goBack) /* binding:main-thread-wkwebview-go-back */
OBJ_GET(WKWebView, WKWebView, goForward, goForward) /* binding:main-thread-wkwebview-go-forward */
OBJ_GET(WKWebView, WKWebView, reload, reload) /* binding:main-thread-wkwebview-reload */
VOID_METHOD(WKWebView, WKWebView, stopLoading, stopLoading) /* binding:main-thread-wkwebview-stop-loading */
