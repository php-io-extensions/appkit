#include "runtime.h"
#import <QuartzCore/QuartzCore.h>
#include "../stubs/CAAnimation_arginfo.h"

void appkit_register_CAAnimation(int module_number)
{
	register_CAAnimation_symbols(module_number);

	appkit_ce_CAAnimation = register_class_CAAnimation(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_CAAnimation);
	appkit_map_objc_class("CAAnimation", appkit_ce_CAAnimation);

	appkit_ce_CAPropertyAnimation = register_class_CAPropertyAnimation(appkit_ce_CAAnimation);
	appkit_object_setup(appkit_ce_CAPropertyAnimation);
	appkit_map_objc_class("CAPropertyAnimation", appkit_ce_CAPropertyAnimation);

	appkit_ce_CABasicAnimation = register_class_CABasicAnimation(appkit_ce_CAPropertyAnimation);
	appkit_object_setup(appkit_ce_CABasicAnimation);
	appkit_map_objc_class("CABasicAnimation", appkit_ce_CABasicAnimation);
}

#define THIS_ANIMATION ((CAAnimation *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))
#define THIS_PROPERTY ((CAPropertyAnimation *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))
#define THIS_BASIC ((CABasicAnimation *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

/* CAAnimation */

ZEND_METHOD(CAAnimation, animation)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(Class) appkit_called_class(execute_data) animation]);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, duration)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_DOUBLE((double) THIS_ANIMATION.duration);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, setDuration)
{
	double duration;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(duration)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_ANIMATION.duration = (CFTimeInterval) duration;
	APPKIT_END
}

ZEND_METHOD(CAAnimation, beginTime)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_DOUBLE((double) THIS_ANIMATION.beginTime);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, setBeginTime)
{
	double begin_time;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(begin_time)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_ANIMATION.beginTime = (CFTimeInterval) begin_time;
	APPKIT_END
}

ZEND_METHOD(CAAnimation, timingFunction)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, THIS_ANIMATION.timingFunction);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, setTimingFunction)
{
	zend_object *function = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(function, appkit_ce_CAMediaTimingFunction)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_ANIMATION.timingFunction = function != NULL ? (CAMediaTimingFunction *) APPKIT_ID(function) : nil;
	APPKIT_END
}

ZEND_METHOD(CAAnimation, fillMode)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_STR(appkit_zend_string((CFStringRef) THIS_ANIMATION.fillMode));
	APPKIT_END
}

ZEND_METHOD(CAAnimation, setFillMode)
{
	zend_string *fill_mode;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(fill_mode)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_ANIMATION.fillMode = appkit_nsstring(fill_mode);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, isRemovedOnCompletion)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_BOOL(THIS_ANIMATION.isRemovedOnCompletion);
	APPKIT_END
}

ZEND_METHOD(CAAnimation, setRemovedOnCompletion)
{
	bool removed;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(removed)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_ANIMATION.removedOnCompletion = removed;
	APPKIT_END
}

/* CAPropertyAnimation */

ZEND_METHOD(CAPropertyAnimation, animationWithKeyPath)
{
	zend_string *path = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR_OR_NULL(path)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(Class) appkit_called_class(execute_data) animationWithKeyPath:(path != NULL ? appkit_nsstring(path) : nil)]);
	APPKIT_END
}

ZEND_METHOD(CAPropertyAnimation, keyPath)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		NSString *path = THIS_PROPERTY.keyPath;
		if (path == nil) {
			RETURN_NULL();
		}
		RETURN_STR(appkit_zend_string((CFStringRef) path));
	APPKIT_END
}

ZEND_METHOD(CAPropertyAnimation, setKeyPath)
{
	zend_string *path = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR_OR_NULL(path)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_PROPERTY.keyPath = path != NULL ? appkit_nsstring(path) : nil;
	APPKIT_END
}

ZEND_METHOD(CAPropertyAnimation, isAdditive)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_BOOL(THIS_PROPERTY.isAdditive);
	APPKIT_END
}

ZEND_METHOD(CAPropertyAnimation, setAdditive)
{
	bool additive;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(additive)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		THIS_PROPERTY.additive = additive;
	APPKIT_END
}

/* CABasicAnimation: from, to and by are id-typed, any object Core Animation can interpolate. */

#define APPKIT_BASIC_VALUE(getter, setter) \
ZEND_METHOD(CABasicAnimation, getter) \
{ \
	ZEND_PARSE_PARAMETERS_NONE(); \
	APPKIT_BEGIN \
		appkit_box_objc(return_value, THIS_BASIC.getter); \
	APPKIT_END \
} \
ZEND_METHOD(CABasicAnimation, setter) \
{ \
	zend_object *value = NULL; \
	ZEND_PARSE_PARAMETERS_START(1, 1) \
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(value, appkit_ce_NSObject) \
	ZEND_PARSE_PARAMETERS_END(); \
	APPKIT_BEGIN \
		THIS_BASIC.getter = value != NULL ? APPKIT_ID(value) : nil; \
	APPKIT_END \
}

APPKIT_BASIC_VALUE(fromValue, setFromValue)
APPKIT_BASIC_VALUE(toValue, setToValue)
APPKIT_BASIC_VALUE(byValue, setByValue)
