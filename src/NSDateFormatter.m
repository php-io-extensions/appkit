/*
 * NSDateFormatter: how a locale writes a date. Not a UI class: any thread may call it.
 */

#include "runtime.h"
#include "controls.h"
#include "../stubs/NSDateFormatter_arginfo.h"

void appkit_register_NSDateFormatter(void)
{
	APPKIT_MAP(NSDateFormatter, appkit_ce_NSObject);
}

ZEND_METHOD(NSDateFormatter, dateFormatFromTemplateOptionsLocale)
{
	zend_string *tmplate;
	zend_long opts;
	zend_object *locale = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(tmplate)
		Z_PARAM_LONG(opts)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(locale, appkit_ce_NSLocale)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSString *format = [NSDateFormatter dateFormatFromTemplate:appkit_nsstring(tmplate) options:(NSUInteger) opts
			locale:locale ? (NSLocale *) APPKIT_ID(locale) : nil];
		if (format) {
			RETVAL_STRING([format UTF8String]);
		} else {
			RETVAL_NULL();
		}
	APPKIT_END
}
