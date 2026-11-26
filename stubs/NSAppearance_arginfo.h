/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: e08875f9970474b7f7aba90265022536741f2503 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSAppearance_appearanceNamed, 0, 1, NSAppearance, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSAppearance_name, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSAppearance, appearanceNamed);
ZEND_METHOD(NSAppearance, name);

static const zend_function_entry class_NSAppearance_methods[] = {
	ZEND_ME(NSAppearance, appearanceNamed, arginfo_class_NSAppearance_appearanceNamed, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSAppearance, name, arginfo_class_NSAppearance_name, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_NSAppearance_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("NSAppearanceNameAqua", appkit_cfstring_constant((CFStringRef) NSAppearanceNameAqua), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("NSAppearanceNameDarkAqua", appkit_cfstring_constant((CFStringRef) NSAppearanceNameDarkAqua), CONST_PERSISTENT);
}

static zend_class_entry *register_class_NSAppearance(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSAppearance", class_NSAppearance_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
