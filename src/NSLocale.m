/*
 * NSLocale: a region's conventions. Not a UI class: any thread may call it.
 */

#include "runtime.h"
#include "controls.h"
#include "../stubs/NSLocale_arginfo.h"

void appkit_register_NSLocale(void)
{
	APPKIT_MAP(NSLocale, appkit_ce_NSObject);
}

ANY_METHOD(NSLocale, currentLocale, PARSE_NONE, appkit_box_objc(return_value, [NSLocale currentLocale]);)

ANY_METHOD(NSLocale, localeWithLocaleIdentifier, PARSE_STR,
	appkit_box_objc(return_value, [NSLocale localeWithLocaleIdentifier:appkit_nsstring(v)]);
)

ANY_STR_GET(NSLocale, NSLocale, localeIdentifier, localeIdentifier)
