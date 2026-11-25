#include "runtime.h"
#include "../stubs/NSGestureRecognizer_arginfo.h"

_Static_assert(NSGestureRecognizerStatePossible == 0 && NSGestureRecognizerStateBegan == 1 && NSGestureRecognizerStateChanged == 2
	&& NSGestureRecognizerStateEnded == 3 && NSGestureRecognizerStateCancelled == 4 && NSGestureRecognizerStateFailed == 5
	&& NSGestureRecognizerStateRecognized == NSGestureRecognizerStateEnded, "NSGestureRecognizerState values moved");

void appkit_register_NSGestureRecognizer(void)
{
	appkit_ce_NSGestureRecognizerState = register_class_NSGestureRecognizerState();
	appkit_ce_NSGestureRecognizer = register_class_NSGestureRecognizer(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSGestureRecognizer);
	appkit_map_objc_class("NSGestureRecognizer", appkit_ce_NSGestureRecognizer);
	appkit_ce_NSClickGestureRecognizer = register_class_NSClickGestureRecognizer(appkit_ce_NSGestureRecognizer);
	appkit_object_setup(appkit_ce_NSClickGestureRecognizer);
	appkit_map_objc_class("NSClickGestureRecognizer", appkit_ce_NSClickGestureRecognizer);
}

#define THIS_RECOGNIZER ((NSGestureRecognizer *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))
#define THIS_CLICK ((NSClickGestureRecognizer *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(NSGestureRecognizer, initWithTargetAction)
{
	zend_object *target = NULL;
	zend_string *action = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(target, appkit_ce_NSObject)
		Z_PARAM_STR_OR_NULL(action)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSGestureRecognizer *recognizer = [[(Class) appkit_called_class(execute_data) alloc]
			initWithTarget:(target != NULL ? APPKIT_ID(target) : nil)
			action:(action != NULL ? sel_registerName(ZSTR_VAL(action)) : NULL)];
		appkit_box_objc(return_value, recognizer);
		[recognizer release];
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, isEnabled)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_BOOL([THIS_RECOGNIZER isEnabled]);
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, setEnabled)
{
	bool enabled;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(enabled)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		[THIS_RECOGNIZER setEnabled:enabled];
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, state)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_return_enum(return_value, appkit_ce_NSGestureRecognizerState, (zend_long) [THIS_RECOGNIZER state], false);
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, delaysPrimaryMouseButtonEvents)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_BOOL([THIS_RECOGNIZER delaysPrimaryMouseButtonEvents]);
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, setDelaysPrimaryMouseButtonEvents)
{
	bool delays;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(delays)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		[THIS_RECOGNIZER setDelaysPrimaryMouseButtonEvents:delays];
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, locationInView)
{
	zend_object *view = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(view, appkit_ce_NSView)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_return_point(return_value, [THIS_RECOGNIZER locationInView:(view != NULL ? (NSView *) APPKIT_ID(view) : nil)]);
	APPKIT_END
}

ZEND_METHOD(NSGestureRecognizer, view)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [THIS_RECOGNIZER view]);
	APPKIT_END
}

ZEND_METHOD(NSClickGestureRecognizer, buttonMask)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_LONG((zend_long) [THIS_CLICK buttonMask]);
	APPKIT_END
}

ZEND_METHOD(NSClickGestureRecognizer, setButtonMask)
{
	zend_long mask;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(mask)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		[THIS_CLICK setButtonMask:(NSUInteger) mask];
	APPKIT_END
}

ZEND_METHOD(NSClickGestureRecognizer, numberOfClicksRequired)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_LONG((zend_long) [THIS_CLICK numberOfClicksRequired]);
	APPKIT_END
}

ZEND_METHOD(NSClickGestureRecognizer, setNumberOfClicksRequired)
{
	zend_long clicks;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(clicks)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		[THIS_CLICK setNumberOfClicksRequired:(NSInteger) clicks];
	APPKIT_END
}
