/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 1815019d911631c2237b873712e2ddca77b1dd02 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSLocale_currentLocale, 0, 0, NSLocale, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSLocale_localeWithLocaleIdentifier, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, ident, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSLocale_localeIdentifier, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSLocale, currentLocale);
ZEND_METHOD(NSLocale, localeWithLocaleIdentifier);
ZEND_METHOD(NSLocale, localeIdentifier);

static const zend_function_entry class_NSLocale_methods[] = {
	ZEND_ME(NSLocale, currentLocale, arginfo_class_NSLocale_currentLocale, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSLocale, localeWithLocaleIdentifier, arginfo_class_NSLocale_localeWithLocaleIdentifier, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSLocale, localeIdentifier, arginfo_class_NSLocale_localeIdentifier, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSLocale(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSLocale", class_NSLocale_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
