#include "runtime.h"
#import <QuartzCore/QuartzCore.h>
#include "../stubs/CAMediaTimingFunction_arginfo.h"

void appkit_register_CAMediaTimingFunction(int module_number)
{
	register_CAMediaTimingFunction_symbols(module_number);
	appkit_ce_CAMediaTimingFunction = register_class_CAMediaTimingFunction(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_CAMediaTimingFunction);
	appkit_map_objc_class("CAMediaTimingFunction", appkit_ce_CAMediaTimingFunction);
}

ZEND_METHOD(CAMediaTimingFunction, functionWithName)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(Class) appkit_called_class(execute_data) functionWithName:appkit_nsstring(name)]);
	APPKIT_END
}

ZEND_METHOD(CAMediaTimingFunction, functionWithControlPoints)
{
	double c1x, c1y, c2x, c2y;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(c1x)
		Z_PARAM_DOUBLE(c1y)
		Z_PARAM_DOUBLE(c2x)
		Z_PARAM_DOUBLE(c2y)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(Class) appkit_called_class(execute_data) functionWithControlPoints:(float) c1x :(float) c1y :(float) c2x :(float) c2y]);
	APPKIT_END
}
