/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 2e5c6f4933b2d6e0efc9e8b67481db686ba94e9d */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAMediaTimingFunction_functionWithName, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAMediaTimingFunction_functionWithControlPoints, 0, 4, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, c1x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, c1y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, c2x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, c2y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(CAMediaTimingFunction, functionWithName);
ZEND_METHOD(CAMediaTimingFunction, functionWithControlPoints);

static const zend_function_entry class_CAMediaTimingFunction_methods[] = {
	ZEND_ME(CAMediaTimingFunction, functionWithName, arginfo_class_CAMediaTimingFunction_functionWithName, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CAMediaTimingFunction, functionWithControlPoints, arginfo_class_CAMediaTimingFunction_functionWithControlPoints, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_CAMediaTimingFunction_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("kCAMediaTimingFunctionLinear", appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionLinear), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAMediaTimingFunctionEaseIn", appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseIn), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAMediaTimingFunctionEaseOut", appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseOut), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAMediaTimingFunctionEaseInEaseOut", appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseInEaseOut), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAMediaTimingFunctionDefault", appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionDefault), CONST_PERSISTENT);
}

static zend_class_entry *register_class_CAMediaTimingFunction(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CAMediaTimingFunction", class_CAMediaTimingFunction_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
