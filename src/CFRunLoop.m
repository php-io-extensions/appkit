#include "runtime.h"
#include "../stubs/CFRunLoop_arginfo.h"

void appkit_register_CFRunLoop(int module_number)
{
	register_CFRunLoop_symbols(module_number);

	appkit_ce_CFRunLoopRunResult = register_class_CFRunLoopRunResult();

	appkit_ce_CFRunLoop = register_class_CFRunLoop(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CFRunLoop);

	appkit_ce_CFRunLoopSource = register_class_CFRunLoopSource(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CFRunLoopSource);

	appkit_ce_CFRunLoopObserver = register_class_CFRunLoopObserver(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CFRunLoopObserver);
}

#define THIS_LOOP ((CFRunLoopRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)))
#define THIS_SOURCE ((CFRunLoopSourceRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)))
#define THIS_OBSERVER ((CFRunLoopObserverRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)))

/* CFRunLoopObserverCallBack: hands the observer and the activity it was called at to the PHP callout. */
static void appkit_observer_callout(CFRunLoopObserverRef observer, CFRunLoopActivity activity, void *info)
{
	zval argv[2];

	if (!appkit_callout_can_enter((appkit_callout *) info)) {
		return;
	}
	appkit_box_cf(&argv[0], observer);
	ZVAL_LONG(&argv[1], (zend_long) activity);

	appkit_callout_invoke((appkit_callout *) info, 2, argv);

	zval_ptr_dtor(&argv[0]);
}

static void appkit_observer_detach(CFTypeRef owner)
{
	CFRunLoopObserverInvalidate((CFRunLoopObserverRef) owner);
}

ZEND_METHOD(CFRunLoopObserver, create)
{
	zend_object *allocator;
	zend_long activities;
	bool repeats;
	zend_long order;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(allocator, appkit_ce_CFAllocator)
		Z_PARAM_LONG(activities)
		Z_PARAM_BOOL(repeats)
		Z_PARAM_LONG(order)
		Z_PARAM_FUNC(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	appkit_callout *callout = appkit_callout_new(&fci.function_name, appkit_observer_detach);
	CFRunLoopObserverContext context = {
		.version = 0,
		.info = callout,
		.retain = appkit_callout_retain,
		.release = appkit_callout_release,
		.copyDescription = NULL,
	};

	/* Held across the create so a failed create frees the record here and a successful one leaves CF's reference. */
	appkit_callout_retain(callout);
	CFRunLoopObserverRef ref = CFRunLoopObserverCreate(allocator ? (CFAllocatorRef) APPKIT_CF(allocator) : NULL,
		(CFOptionFlags) activities, repeats, (CFIndex) order, appkit_observer_callout, &context);

	if (ref != NULL) {
		callout->owner = ref;
	}
	appkit_callout_release(callout);

	if (ref == NULL) {
		RETURN_NULL();
	}

	appkit_box_cf(return_value, ref);
	CFRelease(ref);
}

ZEND_METHOD(CFRunLoopObserver, getActivities)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CFRunLoopObserverGetActivities(THIS_OBSERVER));
}

ZEND_METHOD(CFRunLoopObserver, doesRepeat)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(CFRunLoopObserverDoesRepeat(THIS_OBSERVER));
}

ZEND_METHOD(CFRunLoopObserver, getOrder)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CFRunLoopObserverGetOrder(THIS_OBSERVER));
}

ZEND_METHOD(CFRunLoopObserver, invalidate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFRunLoopObserverInvalidate(THIS_OBSERVER);
}

ZEND_METHOD(CFRunLoopObserver, isValid)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(CFRunLoopObserverIsValid(THIS_OBSERVER));
}

ZEND_METHOD(CFRunLoop, addObserver)
{
	zend_object *observer;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(observer, appkit_ce_CFRunLoopObserver)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	CFRunLoopAddObserver(THIS_LOOP, (CFRunLoopObserverRef) APPKIT_CF(observer), cf_mode);
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoop, removeObserver)
{
	zend_object *observer;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(observer, appkit_ce_CFRunLoopObserver)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	CFRunLoopRemoveObserver(THIS_LOOP, (CFRunLoopObserverRef) APPKIT_CF(observer), cf_mode);
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoop, containsObserver)
{
	zend_object *observer;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(observer, appkit_ce_CFRunLoopObserver)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	RETVAL_BOOL(CFRunLoopContainsObserver(THIS_LOOP, (CFRunLoopObserverRef) APPKIT_CF(observer), cf_mode));
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoop, getMain)
{
	ZEND_PARSE_PARAMETERS_NONE();

	appkit_box_cf(return_value, CFRunLoopGetMain());
}

ZEND_METHOD(CFRunLoop, getCurrent)
{
	ZEND_PARSE_PARAMETERS_NONE();

	appkit_box_cf(return_value, CFRunLoopGetCurrent());
}

ZEND_METHOD(CFRunLoop, run)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		CFRunLoopRun();
	APPKIT_END
}

ZEND_METHOD(CFRunLoop, runInMode)
{
	zend_string *mode;
	double seconds;
	bool return_after_source_handled;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(mode)
		Z_PARAM_DOUBLE(seconds)
		Z_PARAM_BOOL(return_after_source_handled)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	CFRunLoopRunResult result = kCFRunLoopRunFinished;

	@autoreleasepool {
		@try {
			result = CFRunLoopRunInMode(cf_mode, seconds, return_after_source_handled);
		} @catch (NSException *e) {
			CFRelease(cf_mode);
			appkit_throw_nsexception(e);
			RETURN_THROWS();
		}
	}

	CFRelease(cf_mode);
	appkit_return_enum(return_value, appkit_ce_CFRunLoopRunResult, (zend_long) result, false);
}

ZEND_METHOD(CFRunLoop, stop)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFRunLoopStop(THIS_LOOP);
}

ZEND_METHOD(CFRunLoop, wakeUp)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFRunLoopWakeUp(THIS_LOOP);
}

ZEND_METHOD(CFRunLoop, isWaiting)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(CFRunLoopIsWaiting(THIS_LOOP));
}

ZEND_METHOD(CFRunLoop, copyCurrentMode)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFStringRef mode = CFRunLoopCopyCurrentMode(THIS_LOOP);

	if (mode == NULL) {
		RETURN_NULL();
	}

	RETVAL_STR(appkit_zend_string(mode));
	CFRelease(mode);
}

ZEND_METHOD(CFRunLoop, addSource)
{
	zend_object *source;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(source, appkit_ce_CFRunLoopSource)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	CFRunLoopAddSource(THIS_LOOP, (CFRunLoopSourceRef) APPKIT_CF(source), cf_mode);
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoop, removeSource)
{
	zend_object *source;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(source, appkit_ce_CFRunLoopSource)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	CFRunLoopRemoveSource(THIS_LOOP, (CFRunLoopSourceRef) APPKIT_CF(source), cf_mode);
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoop, containsSource)
{
	zend_object *source;
	zend_string *mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(source, appkit_ce_CFRunLoopSource)
		Z_PARAM_STR(mode)
	ZEND_PARSE_PARAMETERS_END();

	CFStringRef cf_mode = appkit_run_loop_mode(mode);
	RETVAL_BOOL(CFRunLoopContainsSource(THIS_LOOP, (CFRunLoopSourceRef) APPKIT_CF(source), cf_mode));
	CFRelease(cf_mode);
}

ZEND_METHOD(CFRunLoopSource, getOrder)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CFRunLoopSourceGetOrder(THIS_SOURCE));
}

ZEND_METHOD(CFRunLoopSource, invalidate)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFRunLoopSourceInvalidate(THIS_SOURCE);
}

ZEND_METHOD(CFRunLoopSource, isValid)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(CFRunLoopSourceIsValid(THIS_SOURCE));
}

ZEND_METHOD(CFRunLoopSource, signal)
{
	ZEND_PARSE_PARAMETERS_NONE();

	CFRunLoopSourceSignal(THIS_SOURCE);
}
