/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 69efc41e3f494774f627074161af2812b672d1a0 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSDraggingInfo_draggingSourceOperationMask, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSDraggingInfo_draggingLocation, 0, 0, NSPoint, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSDraggingInfo_draggingPasteboard, 0, 0, NSPasteboard, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSDraggingInfo_setNumberOfValidItemsForDrop, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, numberOfValidItemsForDrop, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSDraggingInfo, draggingSourceOperationMask);
ZEND_METHOD(NSDraggingInfo, draggingLocation);
ZEND_METHOD(NSDraggingInfo, draggingPasteboard);
ZEND_METHOD(NSDraggingInfo, setNumberOfValidItemsForDrop);

static const zend_function_entry class_NSDraggingInfo_methods[] = {
	ZEND_ME(NSDraggingInfo, draggingSourceOperationMask, arginfo_class_NSDraggingInfo_draggingSourceOperationMask, ZEND_ACC_PUBLIC)
	ZEND_ME(NSDraggingInfo, draggingLocation, arginfo_class_NSDraggingInfo_draggingLocation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSDraggingInfo, draggingPasteboard, arginfo_class_NSDraggingInfo_draggingPasteboard, ZEND_ACC_PUBLIC)
	ZEND_ME(NSDraggingInfo, setNumberOfValidItemsForDrop, arginfo_class_NSDraggingInfo_setNumberOfValidItemsForDrop, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSDragOperation(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSDragOperation", IS_LONG, NULL);

	zval enum_case_NONE_value;
	ZVAL_LONG(&enum_case_NONE_value, 0);
	zend_enum_add_case_cstr(class_entry, "NONE", &enum_case_NONE_value);

	zval enum_case_COPY_value;
	ZVAL_LONG(&enum_case_COPY_value, 1);
	zend_enum_add_case_cstr(class_entry, "COPY", &enum_case_COPY_value);

	zval enum_case_LINK_value;
	ZVAL_LONG(&enum_case_LINK_value, 2);
	zend_enum_add_case_cstr(class_entry, "LINK", &enum_case_LINK_value);

	zval enum_case_GENERIC_value;
	ZVAL_LONG(&enum_case_GENERIC_value, 4);
	zend_enum_add_case_cstr(class_entry, "GENERIC", &enum_case_GENERIC_value);

	zval enum_case_PRIVATE_value;
	ZVAL_LONG(&enum_case_PRIVATE_value, 8);
	zend_enum_add_case_cstr(class_entry, "PRIVATE", &enum_case_PRIVATE_value);

	zval enum_case_MOVE_value;
	ZVAL_LONG(&enum_case_MOVE_value, 16);
	zend_enum_add_case_cstr(class_entry, "MOVE", &enum_case_MOVE_value);

	zval enum_case_DELETE_value;
	ZVAL_LONG(&enum_case_DELETE_value, 32);
	zend_enum_add_case_cstr(class_entry, "DELETE", &enum_case_DELETE_value);

	zval enum_case_EVERY_value;
	ZVAL_LONG(&enum_case_EVERY_value, -1);
	zend_enum_add_case_cstr(class_entry, "EVERY", &enum_case_EVERY_value);

	return class_entry;
}

static zend_class_entry *register_class_NSDraggingInfo(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSDraggingInfo", class_NSDraggingInfo_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
