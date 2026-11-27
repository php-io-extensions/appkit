/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 506668caab16897ba50f0745387cebe4c0698b46 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSURLRequest_requestWithURL, 0, 1, IS_STATIC, 0)
	ZEND_ARG_OBJ_INFO(0, URL, NSURL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSURLRequest_URL, 0, 0, NSURL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebViewConfiguration_init, 0, 0, IS_STATIC, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKWebViewConfiguration_userContentController, 0, 0, WKUserContentController, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebViewConfiguration_setUserContentController, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, userContentController, WKUserContentController, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserScript_initWithSourceInjectionTimeForMainFrameOnly, 0, 3, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, source, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, injectionTime, WKUserScriptInjectionTime, 0)
	ZEND_ARG_TYPE_INFO(0, forMainFrameOnly, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserScript_source, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKUserScript_injectionTime, 0, 0, WKUserScriptInjectionTime, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserScript_isForMainFrameOnly, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_WKUserContentController_init arginfo_class_WKWebViewConfiguration_init

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserContentController_userScripts, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserContentController_addUserScript, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, userScript, WKUserScript, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserContentController_removeAllUserScripts, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserContentController_addScriptMessageHandlerName, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scriptMessageHandler, NSObject, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKUserContentController_removeScriptMessageHandlerForName, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKScriptMessage_body, 0, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKScriptMessage_webView, 0, 0, WKWebView, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_WKScriptMessage_name arginfo_class_WKUserScript_source

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebView_initWithFrameConfiguration, 0, 2, IS_STATIC, 0)
	ZEND_ARG_OBJ_INFO(0, frame, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, configuration, WKWebViewConfiguration, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebView_setNavigationDelegate, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, navigationDelegate, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKWebView_loadRequest, 0, 1, WKNavigation, 1)
	ZEND_ARG_OBJ_INFO(0, request, NSURLRequest, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKWebView_loadFileURLAllowingReadAccessToURL, 0, 2, WKNavigation, 1)
	ZEND_ARG_OBJ_INFO(0, URL, NSURL, 0)
	ZEND_ARG_OBJ_INFO(0, readAccessURL, NSURL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKWebView_loadHTMLStringBaseURL, 0, 2, WKNavigation, 1)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, baseURL, NSURL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebView_evaluateJavaScriptCompletionHandler, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, javaScriptString, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, completionHandler, Closure, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_WKWebView_title, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_WKWebView_URL arginfo_class_NSURLRequest_URL

#define arginfo_class_WKWebView_isLoading arginfo_class_WKUserScript_isForMainFrameOnly

#define arginfo_class_WKWebView_canGoBack arginfo_class_WKUserScript_isForMainFrameOnly

#define arginfo_class_WKWebView_canGoForward arginfo_class_WKUserScript_isForMainFrameOnly

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_WKWebView_goBack, 0, 0, WKNavigation, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_WKWebView_goForward arginfo_class_WKWebView_goBack

#define arginfo_class_WKWebView_reload arginfo_class_WKWebView_goBack

#define arginfo_class_WKWebView_stopLoading arginfo_class_WKUserContentController_removeAllUserScripts

ZEND_METHOD(NSURLRequest, requestWithURL);
ZEND_METHOD(NSURLRequest, URL);
ZEND_METHOD(WKWebViewConfiguration, init);
ZEND_METHOD(WKWebViewConfiguration, userContentController);
ZEND_METHOD(WKWebViewConfiguration, setUserContentController);
ZEND_METHOD(WKUserScript, initWithSourceInjectionTimeForMainFrameOnly);
ZEND_METHOD(WKUserScript, source);
ZEND_METHOD(WKUserScript, injectionTime);
ZEND_METHOD(WKUserScript, isForMainFrameOnly);
ZEND_METHOD(WKUserContentController, init);
ZEND_METHOD(WKUserContentController, userScripts);
ZEND_METHOD(WKUserContentController, addUserScript);
ZEND_METHOD(WKUserContentController, removeAllUserScripts);
ZEND_METHOD(WKUserContentController, addScriptMessageHandlerName);
ZEND_METHOD(WKUserContentController, removeScriptMessageHandlerForName);
ZEND_METHOD(WKScriptMessage, body);
ZEND_METHOD(WKScriptMessage, webView);
ZEND_METHOD(WKScriptMessage, name);
ZEND_METHOD(WKWebView, initWithFrameConfiguration);
ZEND_METHOD(WKWebView, setNavigationDelegate);
ZEND_METHOD(WKWebView, loadRequest);
ZEND_METHOD(WKWebView, loadFileURLAllowingReadAccessToURL);
ZEND_METHOD(WKWebView, loadHTMLStringBaseURL);
ZEND_METHOD(WKWebView, evaluateJavaScriptCompletionHandler);
ZEND_METHOD(WKWebView, title);
ZEND_METHOD(WKWebView, URL);
ZEND_METHOD(WKWebView, isLoading);
ZEND_METHOD(WKWebView, canGoBack);
ZEND_METHOD(WKWebView, canGoForward);
ZEND_METHOD(WKWebView, goBack);
ZEND_METHOD(WKWebView, goForward);
ZEND_METHOD(WKWebView, reload);
ZEND_METHOD(WKWebView, stopLoading);

static const zend_function_entry class_NSURLRequest_methods[] = {
	ZEND_ME(NSURLRequest, requestWithURL, arginfo_class_NSURLRequest_requestWithURL, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSURLRequest, URL, arginfo_class_NSURLRequest_URL, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_WKWebViewConfiguration_methods[] = {
	ZEND_ME(WKWebViewConfiguration, init, arginfo_class_WKWebViewConfiguration_init, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(WKWebViewConfiguration, userContentController, arginfo_class_WKWebViewConfiguration_userContentController, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebViewConfiguration, setUserContentController, arginfo_class_WKWebViewConfiguration_setUserContentController, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_WKUserScript_methods[] = {
	ZEND_ME(WKUserScript, initWithSourceInjectionTimeForMainFrameOnly, arginfo_class_WKUserScript_initWithSourceInjectionTimeForMainFrameOnly, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(WKUserScript, source, arginfo_class_WKUserScript_source, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserScript, injectionTime, arginfo_class_WKUserScript_injectionTime, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserScript, isForMainFrameOnly, arginfo_class_WKUserScript_isForMainFrameOnly, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_WKUserContentController_methods[] = {
	ZEND_ME(WKUserContentController, init, arginfo_class_WKUserContentController_init, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(WKUserContentController, userScripts, arginfo_class_WKUserContentController_userScripts, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserContentController, addUserScript, arginfo_class_WKUserContentController_addUserScript, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserContentController, removeAllUserScripts, arginfo_class_WKUserContentController_removeAllUserScripts, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserContentController, addScriptMessageHandlerName, arginfo_class_WKUserContentController_addScriptMessageHandlerName, ZEND_ACC_PUBLIC)
	ZEND_ME(WKUserContentController, removeScriptMessageHandlerForName, arginfo_class_WKUserContentController_removeScriptMessageHandlerForName, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_WKScriptMessage_methods[] = {
	ZEND_ME(WKScriptMessage, body, arginfo_class_WKScriptMessage_body, ZEND_ACC_PUBLIC)
	ZEND_ME(WKScriptMessage, webView, arginfo_class_WKScriptMessage_webView, ZEND_ACC_PUBLIC)
	ZEND_ME(WKScriptMessage, name, arginfo_class_WKScriptMessage_name, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_WKWebView_methods[] = {
	ZEND_ME(WKWebView, initWithFrameConfiguration, arginfo_class_WKWebView_initWithFrameConfiguration, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(WKWebView, setNavigationDelegate, arginfo_class_WKWebView_setNavigationDelegate, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, loadRequest, arginfo_class_WKWebView_loadRequest, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, loadFileURLAllowingReadAccessToURL, arginfo_class_WKWebView_loadFileURLAllowingReadAccessToURL, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, loadHTMLStringBaseURL, arginfo_class_WKWebView_loadHTMLStringBaseURL, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, evaluateJavaScriptCompletionHandler, arginfo_class_WKWebView_evaluateJavaScriptCompletionHandler, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, title, arginfo_class_WKWebView_title, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, URL, arginfo_class_WKWebView_URL, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, isLoading, arginfo_class_WKWebView_isLoading, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, canGoBack, arginfo_class_WKWebView_canGoBack, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, canGoForward, arginfo_class_WKWebView_canGoForward, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, goBack, arginfo_class_WKWebView_goBack, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, goForward, arginfo_class_WKWebView_goForward, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, reload, arginfo_class_WKWebView_reload, ZEND_ACC_PUBLIC)
	ZEND_ME(WKWebView, stopLoading, arginfo_class_WKWebView_stopLoading, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSURLRequest(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSURLRequest", class_NSURLRequest_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKNavigation(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKNavigation", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKWebViewConfiguration(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKWebViewConfiguration", class_WKWebViewConfiguration_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKUserScriptInjectionTime(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("WKUserScriptInjectionTime", IS_LONG, NULL);

	zval enum_case_AT_DOCUMENT_START_value;
	ZVAL_LONG(&enum_case_AT_DOCUMENT_START_value, 0);
	zend_enum_add_case_cstr(class_entry, "AT_DOCUMENT_START", &enum_case_AT_DOCUMENT_START_value);

	zval enum_case_AT_DOCUMENT_END_value;
	ZVAL_LONG(&enum_case_AT_DOCUMENT_END_value, 1);
	zend_enum_add_case_cstr(class_entry, "AT_DOCUMENT_END", &enum_case_AT_DOCUMENT_END_value);

	return class_entry;
}

static zend_class_entry *register_class_WKUserScript(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKUserScript", class_WKUserScript_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKUserContentController(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKUserContentController", class_WKUserContentController_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKScriptMessage(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKScriptMessage", class_WKScriptMessage_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_WKWebView(zend_class_entry *class_entry_NSView)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "WKWebView", class_WKWebView_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSView, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
