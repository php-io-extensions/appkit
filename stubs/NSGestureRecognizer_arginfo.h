/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 2a124d8c5a3caaf47364fd24f22a5887f96bb876 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSGestureRecognizer_initWithTargetAction, 0, 2, IS_STATIC, 0)
	ZEND_ARG_OBJ_INFO(0, target, NSObject, 1)
	ZEND_ARG_TYPE_INFO(0, action, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSGestureRecognizer_isEnabled, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSGestureRecognizer_setEnabled, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, enabled, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSGestureRecognizer_state, 0, 0, NSGestureRecognizerState, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSGestureRecognizer_delaysPrimaryMouseButtonEvents arginfo_class_NSGestureRecognizer_isEnabled

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSGestureRecognizer_setDelaysPrimaryMouseButtonEvents, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, delaysPrimaryMouseButtonEvents, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSGestureRecognizer_locationInView, 0, 1, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, view, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSGestureRecognizer_view, 0, 0, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSClickGestureRecognizer_buttonMask, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSClickGestureRecognizer_setButtonMask, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, buttonMask, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSClickGestureRecognizer_numberOfClicksRequired arginfo_class_NSClickGestureRecognizer_buttonMask

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSClickGestureRecognizer_setNumberOfClicksRequired, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, numberOfClicksRequired, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSGestureRecognizer, initWithTargetAction);
ZEND_METHOD(NSGestureRecognizer, isEnabled);
ZEND_METHOD(NSGestureRecognizer, setEnabled);
ZEND_METHOD(NSGestureRecognizer, state);
ZEND_METHOD(NSGestureRecognizer, delaysPrimaryMouseButtonEvents);
ZEND_METHOD(NSGestureRecognizer, setDelaysPrimaryMouseButtonEvents);
ZEND_METHOD(NSGestureRecognizer, locationInView);
ZEND_METHOD(NSGestureRecognizer, view);
ZEND_METHOD(NSClickGestureRecognizer, buttonMask);
ZEND_METHOD(NSClickGestureRecognizer, setButtonMask);
ZEND_METHOD(NSClickGestureRecognizer, numberOfClicksRequired);
ZEND_METHOD(NSClickGestureRecognizer, setNumberOfClicksRequired);

static const zend_function_entry class_NSGestureRecognizer_methods[] = {
	ZEND_ME(NSGestureRecognizer, initWithTargetAction, arginfo_class_NSGestureRecognizer_initWithTargetAction, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSGestureRecognizer, isEnabled, arginfo_class_NSGestureRecognizer_isEnabled, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, setEnabled, arginfo_class_NSGestureRecognizer_setEnabled, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, state, arginfo_class_NSGestureRecognizer_state, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, delaysPrimaryMouseButtonEvents, arginfo_class_NSGestureRecognizer_delaysPrimaryMouseButtonEvents, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, setDelaysPrimaryMouseButtonEvents, arginfo_class_NSGestureRecognizer_setDelaysPrimaryMouseButtonEvents, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, locationInView, arginfo_class_NSGestureRecognizer_locationInView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSGestureRecognizer, view, arginfo_class_NSGestureRecognizer_view, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSClickGestureRecognizer_methods[] = {
	ZEND_ME(NSClickGestureRecognizer, buttonMask, arginfo_class_NSClickGestureRecognizer_buttonMask, ZEND_ACC_PUBLIC)
	ZEND_ME(NSClickGestureRecognizer, setButtonMask, arginfo_class_NSClickGestureRecognizer_setButtonMask, ZEND_ACC_PUBLIC)
	ZEND_ME(NSClickGestureRecognizer, numberOfClicksRequired, arginfo_class_NSClickGestureRecognizer_numberOfClicksRequired, ZEND_ACC_PUBLIC)
	ZEND_ME(NSClickGestureRecognizer, setNumberOfClicksRequired, arginfo_class_NSClickGestureRecognizer_setNumberOfClicksRequired, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSGestureRecognizerState(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSGestureRecognizerState", IS_LONG, NULL);

	zval enum_case_POSSIBLE_value;
	ZVAL_LONG(&enum_case_POSSIBLE_value, 0);
	zend_enum_add_case_cstr(class_entry, "POSSIBLE", &enum_case_POSSIBLE_value);

	zval enum_case_BEGAN_value;
	ZVAL_LONG(&enum_case_BEGAN_value, 1);
	zend_enum_add_case_cstr(class_entry, "BEGAN", &enum_case_BEGAN_value);

	zval enum_case_CHANGED_value;
	ZVAL_LONG(&enum_case_CHANGED_value, 2);
	zend_enum_add_case_cstr(class_entry, "CHANGED", &enum_case_CHANGED_value);

	zval enum_case_ENDED_value;
	ZVAL_LONG(&enum_case_ENDED_value, 3);
	zend_enum_add_case_cstr(class_entry, "ENDED", &enum_case_ENDED_value);

	zval enum_case_CANCELLED_value;
	ZVAL_LONG(&enum_case_CANCELLED_value, 4);
	zend_enum_add_case_cstr(class_entry, "CANCELLED", &enum_case_CANCELLED_value);

	zval enum_case_FAILED_value;
	ZVAL_LONG(&enum_case_FAILED_value, 5);
	zend_enum_add_case_cstr(class_entry, "FAILED", &enum_case_FAILED_value);

	return class_entry;
}

static zend_class_entry *register_class_NSGestureRecognizer(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSGestureRecognizer", class_NSGestureRecognizer_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSClickGestureRecognizer(zend_class_entry *class_entry_NSGestureRecognizer)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSClickGestureRecognizer", class_NSClickGestureRecognizer_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSGestureRecognizer, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
