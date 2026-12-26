/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 7dbf2e0e7750dda8a4bc85bd497e8fe3684d0cff */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSPasteboard_generalPasteboard, 0, 0, NSPasteboard, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSPasteboard_pasteboardWithUniqueName arginfo_class_NSPasteboard_generalPasteboard

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_releaseGlobally, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_writeObjects, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, objects, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_readObjectsForClassesOptions, 0, 2, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, classArray, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, options, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_clearContents, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_setStringForType, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, string, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, dataType, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_stringForType, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, dataType, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSPasteboard_availableTypeFromArray, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, types, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSPasteboard_changeCount arginfo_class_NSPasteboard_clearContents

ZEND_METHOD(NSPasteboard, generalPasteboard);
ZEND_METHOD(NSPasteboard, pasteboardWithUniqueName);
ZEND_METHOD(NSPasteboard, releaseGlobally);
ZEND_METHOD(NSPasteboard, writeObjects);
ZEND_METHOD(NSPasteboard, readObjectsForClassesOptions);
ZEND_METHOD(NSPasteboard, clearContents);
ZEND_METHOD(NSPasteboard, setStringForType);
ZEND_METHOD(NSPasteboard, stringForType);
ZEND_METHOD(NSPasteboard, availableTypeFromArray);
ZEND_METHOD(NSPasteboard, changeCount);

static const zend_function_entry class_NSPasteboard_methods[] = {
	ZEND_ME(NSPasteboard, generalPasteboard, arginfo_class_NSPasteboard_generalPasteboard, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSPasteboard, pasteboardWithUniqueName, arginfo_class_NSPasteboard_pasteboardWithUniqueName, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSPasteboard, releaseGlobally, arginfo_class_NSPasteboard_releaseGlobally, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, writeObjects, arginfo_class_NSPasteboard_writeObjects, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, readObjectsForClassesOptions, arginfo_class_NSPasteboard_readObjectsForClassesOptions, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, clearContents, arginfo_class_NSPasteboard_clearContents, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, setStringForType, arginfo_class_NSPasteboard_setStringForType, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, stringForType, arginfo_class_NSPasteboard_stringForType, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, availableTypeFromArray, arginfo_class_NSPasteboard_availableTypeFromArray, ZEND_ACC_PUBLIC)
	ZEND_ME(NSPasteboard, changeCount, arginfo_class_NSPasteboard_changeCount, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_NSPasteboard_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("NSPasteboardTypeString", appkit_cfstring_constant((CFStringRef) NSPasteboardTypeString), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("NSPasteboardTypeFileURL", appkit_cfstring_constant((CFStringRef) NSPasteboardTypeFileURL), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("NSPasteboardURLReadingFileURLsOnlyKey", appkit_cfstring_constant((CFStringRef) NSPasteboardURLReadingFileURLsOnlyKey), CONST_PERSISTENT);
}

static zend_class_entry *register_class_NSPasteboard(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSPasteboard", class_NSPasteboard_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
