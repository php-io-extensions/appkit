/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: eac3c9f6d13faaad9071c8a38c2342e6de5d5c67 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_animation, 0, 0, IS_STATIC, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_duration, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_setDuration, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, duration, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CAAnimation_beginTime arginfo_class_CAAnimation_duration

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_setBeginTime, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, beginTime, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CAAnimation_timingFunction, 0, 0, CAMediaTimingFunction, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_setTimingFunction, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, timingFunction, CAMediaTimingFunction, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_fillMode, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_setFillMode, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, fillMode, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_isRemovedOnCompletion, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAAnimation_setRemovedOnCompletion, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, removedOnCompletion, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAPropertyAnimation_animationWithKeyPath, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAPropertyAnimation_keyPath, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAPropertyAnimation_setKeyPath, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, keyPath, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CAPropertyAnimation_isAdditive arginfo_class_CAAnimation_isRemovedOnCompletion

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CAPropertyAnimation_setAdditive, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, additive, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CABasicAnimation_fromValue, 0, 0, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CABasicAnimation_setFromValue, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, fromValue, NSObject, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CABasicAnimation_toValue arginfo_class_CABasicAnimation_fromValue

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CABasicAnimation_setToValue, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, toValue, NSObject, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CABasicAnimation_byValue arginfo_class_CABasicAnimation_fromValue

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CABasicAnimation_setByValue, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, byValue, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_METHOD(CAAnimation, animation);
ZEND_METHOD(CAAnimation, duration);
ZEND_METHOD(CAAnimation, setDuration);
ZEND_METHOD(CAAnimation, beginTime);
ZEND_METHOD(CAAnimation, setBeginTime);
ZEND_METHOD(CAAnimation, timingFunction);
ZEND_METHOD(CAAnimation, setTimingFunction);
ZEND_METHOD(CAAnimation, fillMode);
ZEND_METHOD(CAAnimation, setFillMode);
ZEND_METHOD(CAAnimation, isRemovedOnCompletion);
ZEND_METHOD(CAAnimation, setRemovedOnCompletion);
ZEND_METHOD(CAPropertyAnimation, animationWithKeyPath);
ZEND_METHOD(CAPropertyAnimation, keyPath);
ZEND_METHOD(CAPropertyAnimation, setKeyPath);
ZEND_METHOD(CAPropertyAnimation, isAdditive);
ZEND_METHOD(CAPropertyAnimation, setAdditive);
ZEND_METHOD(CABasicAnimation, fromValue);
ZEND_METHOD(CABasicAnimation, setFromValue);
ZEND_METHOD(CABasicAnimation, toValue);
ZEND_METHOD(CABasicAnimation, setToValue);
ZEND_METHOD(CABasicAnimation, byValue);
ZEND_METHOD(CABasicAnimation, setByValue);

static const zend_function_entry class_CAAnimation_methods[] = {
	ZEND_ME(CAAnimation, animation, arginfo_class_CAAnimation_animation, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CAAnimation, duration, arginfo_class_CAAnimation_duration, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, setDuration, arginfo_class_CAAnimation_setDuration, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, beginTime, arginfo_class_CAAnimation_beginTime, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, setBeginTime, arginfo_class_CAAnimation_setBeginTime, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, timingFunction, arginfo_class_CAAnimation_timingFunction, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, setTimingFunction, arginfo_class_CAAnimation_setTimingFunction, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, fillMode, arginfo_class_CAAnimation_fillMode, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, setFillMode, arginfo_class_CAAnimation_setFillMode, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, isRemovedOnCompletion, arginfo_class_CAAnimation_isRemovedOnCompletion, ZEND_ACC_PUBLIC)
	ZEND_ME(CAAnimation, setRemovedOnCompletion, arginfo_class_CAAnimation_setRemovedOnCompletion, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CAPropertyAnimation_methods[] = {
	ZEND_ME(CAPropertyAnimation, animationWithKeyPath, arginfo_class_CAPropertyAnimation_animationWithKeyPath, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CAPropertyAnimation, keyPath, arginfo_class_CAPropertyAnimation_keyPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CAPropertyAnimation, setKeyPath, arginfo_class_CAPropertyAnimation_setKeyPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CAPropertyAnimation, isAdditive, arginfo_class_CAPropertyAnimation_isAdditive, ZEND_ACC_PUBLIC)
	ZEND_ME(CAPropertyAnimation, setAdditive, arginfo_class_CAPropertyAnimation_setAdditive, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CABasicAnimation_methods[] = {
	ZEND_ME(CABasicAnimation, fromValue, arginfo_class_CABasicAnimation_fromValue, ZEND_ACC_PUBLIC)
	ZEND_ME(CABasicAnimation, setFromValue, arginfo_class_CABasicAnimation_setFromValue, ZEND_ACC_PUBLIC)
	ZEND_ME(CABasicAnimation, toValue, arginfo_class_CABasicAnimation_toValue, ZEND_ACC_PUBLIC)
	ZEND_ME(CABasicAnimation, setToValue, arginfo_class_CABasicAnimation_setToValue, ZEND_ACC_PUBLIC)
	ZEND_ME(CABasicAnimation, byValue, arginfo_class_CABasicAnimation_byValue, ZEND_ACC_PUBLIC)
	ZEND_ME(CABasicAnimation, setByValue, arginfo_class_CABasicAnimation_setByValue, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_CAAnimation_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("kCAFillModeForwards", appkit_cfstring_constant((CFStringRef) kCAFillModeForwards), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAFillModeBackwards", appkit_cfstring_constant((CFStringRef) kCAFillModeBackwards), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAFillModeBoth", appkit_cfstring_constant((CFStringRef) kCAFillModeBoth), CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCAFillModeRemoved", appkit_cfstring_constant((CFStringRef) kCAFillModeRemoved), CONST_PERSISTENT);
}

static zend_class_entry *register_class_CAAnimation(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CAAnimation", class_CAAnimation_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CAPropertyAnimation(zend_class_entry *class_entry_CAAnimation)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CAPropertyAnimation", class_CAPropertyAnimation_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CAAnimation, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CABasicAnimation(zend_class_entry *class_entry_CAPropertyAnimation)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CABasicAnimation", class_CABasicAnimation_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CAPropertyAnimation, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
