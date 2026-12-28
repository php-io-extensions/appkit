/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: d9faadcee7cf14b8787df5fcc1a2d7fd35508e1e */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSDateFormatter_dateFormatFromTemplateOptionsLocale, 0, 3, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, tmplate, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, opts, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, locale, NSLocale, 1)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSDateFormatter, dateFormatFromTemplateOptionsLocale);

static const zend_function_entry class_NSDateFormatter_methods[] = {
	ZEND_ME(NSDateFormatter, dateFormatFromTemplateOptionsLocale, arginfo_class_NSDateFormatter_dateFormatFromTemplateOptionsLocale, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSDateFormatter(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSDateFormatter", class_NSDateFormatter_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
