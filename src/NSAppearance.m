/*
 * NSAppearance: a named look. Not a UI class: any thread may call it.
 */

#include "runtime.h"
#include "controls.h"
#include "../stubs/NSAppearance_arginfo.h"

void appkit_register_NSAppearance(int module_number)
{
	register_NSAppearance_symbols(module_number);

	APPKIT_MAP(NSAppearance, appkit_ce_NSObject);
}

ANY_METHOD(NSAppearance, appearanceNamed, PARSE_STR,
	appkit_box_objc(return_value, [NSAppearance appearanceNamed:appkit_nsstring(v)]);
)
ANY_STR_GET(NSAppearance, NSAppearance, name, name)
