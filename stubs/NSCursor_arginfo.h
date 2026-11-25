/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 4482163f5009e3e51361d1675f72a75b860beede */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSCursor_currentCursor, 0, 0, NSCursor, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSCursor_arrowCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_IBeamCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_pointingHandCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_crosshairCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_openHandCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_closedHandCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_operationNotAllowedCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_resizeLeftRightCursor arginfo_class_NSCursor_currentCursor

#define arginfo_class_NSCursor_resizeUpDownCursor arginfo_class_NSCursor_currentCursor

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSCursor_frameResizeCursorFromPositionInDirections, 0, 2, NSCursor, 0)
	ZEND_ARG_OBJ_INFO(0, position, NSCursorFrameResizePosition, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, directions, NSCursorFrameResizeDirections, MAY_BE_LONG, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCursor_set, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSCursor_push arginfo_class_NSCursor_set

#define arginfo_class_NSCursor_pop arginfo_class_NSCursor_set

ZEND_METHOD(NSCursor, currentCursor);
ZEND_METHOD(NSCursor, arrowCursor);
ZEND_METHOD(NSCursor, IBeamCursor);
ZEND_METHOD(NSCursor, pointingHandCursor);
ZEND_METHOD(NSCursor, crosshairCursor);
ZEND_METHOD(NSCursor, openHandCursor);
ZEND_METHOD(NSCursor, closedHandCursor);
ZEND_METHOD(NSCursor, operationNotAllowedCursor);
ZEND_METHOD(NSCursor, resizeLeftRightCursor);
ZEND_METHOD(NSCursor, resizeUpDownCursor);
ZEND_METHOD(NSCursor, frameResizeCursorFromPositionInDirections);
ZEND_METHOD(NSCursor, set);
ZEND_METHOD(NSCursor, push);
ZEND_METHOD(NSCursor, pop);

static const zend_function_entry class_NSCursor_methods[] = {
	ZEND_ME(NSCursor, currentCursor, arginfo_class_NSCursor_currentCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, arrowCursor, arginfo_class_NSCursor_arrowCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, IBeamCursor, arginfo_class_NSCursor_IBeamCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, pointingHandCursor, arginfo_class_NSCursor_pointingHandCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, crosshairCursor, arginfo_class_NSCursor_crosshairCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, openHandCursor, arginfo_class_NSCursor_openHandCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, closedHandCursor, arginfo_class_NSCursor_closedHandCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, operationNotAllowedCursor, arginfo_class_NSCursor_operationNotAllowedCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, resizeLeftRightCursor, arginfo_class_NSCursor_resizeLeftRightCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, resizeUpDownCursor, arginfo_class_NSCursor_resizeUpDownCursor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, frameResizeCursorFromPositionInDirections, arginfo_class_NSCursor_frameResizeCursorFromPositionInDirections, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSCursor, set, arginfo_class_NSCursor_set, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCursor, push, arginfo_class_NSCursor_push, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCursor, pop, arginfo_class_NSCursor_pop, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSCursorFrameResizePosition(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSCursorFrameResizePosition", IS_LONG, NULL);

	zval enum_case_TOP_value;
	ZVAL_LONG(&enum_case_TOP_value, 1);
	zend_enum_add_case_cstr(class_entry, "TOP", &enum_case_TOP_value);

	zval enum_case_LEFT_value;
	ZVAL_LONG(&enum_case_LEFT_value, 2);
	zend_enum_add_case_cstr(class_entry, "LEFT", &enum_case_LEFT_value);

	zval enum_case_BOTTOM_value;
	ZVAL_LONG(&enum_case_BOTTOM_value, 4);
	zend_enum_add_case_cstr(class_entry, "BOTTOM", &enum_case_BOTTOM_value);

	zval enum_case_RIGHT_value;
	ZVAL_LONG(&enum_case_RIGHT_value, 8);
	zend_enum_add_case_cstr(class_entry, "RIGHT", &enum_case_RIGHT_value);

	zval enum_case_TOP_LEFT_value;
	ZVAL_LONG(&enum_case_TOP_LEFT_value, 3);
	zend_enum_add_case_cstr(class_entry, "TOP_LEFT", &enum_case_TOP_LEFT_value);

	zval enum_case_TOP_RIGHT_value;
	ZVAL_LONG(&enum_case_TOP_RIGHT_value, 9);
	zend_enum_add_case_cstr(class_entry, "TOP_RIGHT", &enum_case_TOP_RIGHT_value);

	zval enum_case_BOTTOM_LEFT_value;
	ZVAL_LONG(&enum_case_BOTTOM_LEFT_value, 6);
	zend_enum_add_case_cstr(class_entry, "BOTTOM_LEFT", &enum_case_BOTTOM_LEFT_value);

	zval enum_case_BOTTOM_RIGHT_value;
	ZVAL_LONG(&enum_case_BOTTOM_RIGHT_value, 12);
	zend_enum_add_case_cstr(class_entry, "BOTTOM_RIGHT", &enum_case_BOTTOM_RIGHT_value);

	return class_entry;
}

static zend_class_entry *register_class_NSCursorFrameResizeDirections(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSCursorFrameResizeDirections", IS_LONG, NULL);

	zval enum_case_INWARD_value;
	ZVAL_LONG(&enum_case_INWARD_value, 1);
	zend_enum_add_case_cstr(class_entry, "INWARD", &enum_case_INWARD_value);

	zval enum_case_OUTWARD_value;
	ZVAL_LONG(&enum_case_OUTWARD_value, 2);
	zend_enum_add_case_cstr(class_entry, "OUTWARD", &enum_case_OUTWARD_value);

	zval enum_case_ALL_value;
	ZVAL_LONG(&enum_case_ALL_value, 3);
	zend_enum_add_case_cstr(class_entry, "ALL", &enum_case_ALL_value);

	return class_entry;
}

static zend_class_entry *register_class_NSCursor(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSCursor", class_NSCursor_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
