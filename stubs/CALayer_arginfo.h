/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 726005a65cb5a36a5a8b4deabd63db6604bf33e2 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CALayer_layer, 0, 0, CALayer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_contentsScale, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setContentsScale, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, contentsScale, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_sublayers, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_addSublayer, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, CALayer, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CALayer_backgroundColor, 0, 0, CGColor, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setBackgroundColor, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, backgroundColor, CGColor, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CALayer_borderWidth arginfo_class_CALayer_contentsScale

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setBorderWidth, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, borderWidth, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CALayer_borderColor arginfo_class_CALayer_backgroundColor

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setBorderColor, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, borderColor, CGColor, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CALayer_opacity arginfo_class_CALayer_contentsScale

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CALayer_presentationLayer, 0, 0, CALayer, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_CALayer_contents, 0, 0, NSObject|CFType, MAY_BE_NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setContents, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, contents, NSObject|CFType, MAY_BE_NULL, NULL)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_contentsGravity, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setContentsGravity, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, contentsGravity, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_masksToBounds, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setMasksToBounds, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, masksToBounds, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CALayer_cornerRadius arginfo_class_CALayer_contentsScale

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setCornerRadius, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, cornerRadius, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_maskedCorners, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CALayer_setMaskedCorners, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, maskedCorners, CACornerMask, MAY_BE_LONG, NULL)
ZEND_END_ARG_INFO()

ZEND_METHOD(CALayer, layer);
ZEND_METHOD(CALayer, contentsScale);
ZEND_METHOD(CALayer, setContentsScale);
ZEND_METHOD(CALayer, sublayers);
ZEND_METHOD(CALayer, addSublayer);
ZEND_METHOD(CALayer, backgroundColor);
ZEND_METHOD(CALayer, setBackgroundColor);
ZEND_METHOD(CALayer, borderWidth);
ZEND_METHOD(CALayer, setBorderWidth);
ZEND_METHOD(CALayer, borderColor);
ZEND_METHOD(CALayer, setBorderColor);
ZEND_METHOD(CALayer, opacity);
ZEND_METHOD(CALayer, presentationLayer);
ZEND_METHOD(CALayer, contents);
ZEND_METHOD(CALayer, setContents);
ZEND_METHOD(CALayer, contentsGravity);
ZEND_METHOD(CALayer, setContentsGravity);
ZEND_METHOD(CALayer, masksToBounds);
ZEND_METHOD(CALayer, setMasksToBounds);
ZEND_METHOD(CALayer, cornerRadius);
ZEND_METHOD(CALayer, setCornerRadius);
ZEND_METHOD(CALayer, maskedCorners);
ZEND_METHOD(CALayer, setMaskedCorners);

static const zend_function_entry class_CALayer_methods[] = {
	ZEND_ME(CALayer, layer, arginfo_class_CALayer_layer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CALayer, contentsScale, arginfo_class_CALayer_contentsScale, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setContentsScale, arginfo_class_CALayer_setContentsScale, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, sublayers, arginfo_class_CALayer_sublayers, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, addSublayer, arginfo_class_CALayer_addSublayer, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, backgroundColor, arginfo_class_CALayer_backgroundColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setBackgroundColor, arginfo_class_CALayer_setBackgroundColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, borderWidth, arginfo_class_CALayer_borderWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setBorderWidth, arginfo_class_CALayer_setBorderWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, borderColor, arginfo_class_CALayer_borderColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setBorderColor, arginfo_class_CALayer_setBorderColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, opacity, arginfo_class_CALayer_opacity, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, presentationLayer, arginfo_class_CALayer_presentationLayer, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, contents, arginfo_class_CALayer_contents, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setContents, arginfo_class_CALayer_setContents, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, contentsGravity, arginfo_class_CALayer_contentsGravity, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setContentsGravity, arginfo_class_CALayer_setContentsGravity, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, masksToBounds, arginfo_class_CALayer_masksToBounds, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setMasksToBounds, arginfo_class_CALayer_setMasksToBounds, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, cornerRadius, arginfo_class_CALayer_cornerRadius, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setCornerRadius, arginfo_class_CALayer_setCornerRadius, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, maskedCorners, arginfo_class_CALayer_maskedCorners, ZEND_ACC_PUBLIC)
	ZEND_ME(CALayer, setMaskedCorners, arginfo_class_CALayer_setMaskedCorners, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_CALayer_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("kCAGravityCenter", appkit_cfstring_constant((CFStringRef) kCAGravityCenter), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityTop", appkit_cfstring_constant((CFStringRef) kCAGravityTop), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityBottom", appkit_cfstring_constant((CFStringRef) kCAGravityBottom), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityLeft", appkit_cfstring_constant((CFStringRef) kCAGravityLeft), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityRight", appkit_cfstring_constant((CFStringRef) kCAGravityRight), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityTopLeft", appkit_cfstring_constant((CFStringRef) kCAGravityTopLeft), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityTopRight", appkit_cfstring_constant((CFStringRef) kCAGravityTopRight), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityBottomLeft", appkit_cfstring_constant((CFStringRef) kCAGravityBottomLeft), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityBottomRight", appkit_cfstring_constant((CFStringRef) kCAGravityBottomRight), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityResize", appkit_cfstring_constant((CFStringRef) kCAGravityResize), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityResizeAspect", appkit_cfstring_constant((CFStringRef) kCAGravityResizeAspect), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAGravityResizeAspectFill", appkit_cfstring_constant((CFStringRef) kCAGravityResizeAspectFill), CONST_PERSISTENT);
}

static zend_class_entry *register_class_CACornerMask(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CACornerMask", IS_LONG, NULL);

	zval enum_case_MIN_X_MIN_Y_CORNER_value;
	ZVAL_LONG(&enum_case_MIN_X_MIN_Y_CORNER_value, 1);
	zend_enum_add_case_cstr(class_entry, "MIN_X_MIN_Y_CORNER", &enum_case_MIN_X_MIN_Y_CORNER_value);

	zval enum_case_MAX_X_MIN_Y_CORNER_value;
	ZVAL_LONG(&enum_case_MAX_X_MIN_Y_CORNER_value, 2);
	zend_enum_add_case_cstr(class_entry, "MAX_X_MIN_Y_CORNER", &enum_case_MAX_X_MIN_Y_CORNER_value);

	zval enum_case_MIN_X_MAX_Y_CORNER_value;
	ZVAL_LONG(&enum_case_MIN_X_MAX_Y_CORNER_value, 4);
	zend_enum_add_case_cstr(class_entry, "MIN_X_MAX_Y_CORNER", &enum_case_MIN_X_MAX_Y_CORNER_value);

	zval enum_case_MAX_X_MAX_Y_CORNER_value;
	ZVAL_LONG(&enum_case_MAX_X_MAX_Y_CORNER_value, 8);
	zend_enum_add_case_cstr(class_entry, "MAX_X_MAX_Y_CORNER", &enum_case_MAX_X_MAX_Y_CORNER_value);

	return class_entry;
}

static zend_class_entry *register_class_CALayer(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CALayer", class_CALayer_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
