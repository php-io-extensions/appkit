#include "runtime.h"
#include "../stubs/NSColor_arginfo.h"

void appkit_register_NSColor(void)
{
	appkit_ce_NSColor = register_class_NSColor(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSColor);
	appkit_map_objc_class("NSColor", appkit_ce_NSColor);
	appkit_ce_NSColorSpace = register_class_NSColorSpace(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSColorSpace);
	appkit_map_objc_class("NSColorSpace", appkit_ce_NSColorSpace);
}

#define THIS_COLOR ((NSColor *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(NSColor, colorWithRedGreenBlueAlpha)
{
	double red, green, blue, alpha;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor colorWithRed:red green:green blue:blue alpha:alpha]);
	APPKIT_END
}

ZEND_METHOD(NSColor, controlAccentColor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor controlAccentColor]);
	APPKIT_END
}

ZEND_METHOD(NSColor, linkColor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor linkColor]);
	APPKIT_END
}

ZEND_METHOD(NSColor, separatorColor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor separatorColor]);
	APPKIT_END
}

ZEND_METHOD(NSColor, gridColor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor gridColor]);
	APPKIT_END
}

/* The system's catalog colours: +<name> on NSColor, boxed as it comes. */
#define APPKIT_SYSTEM_COLOR(name) \
ZEND_METHOD(NSColor, name) \
{ \
	ZEND_PARSE_PARAMETERS_NONE(); \
	APPKIT_BEGIN \
		appkit_box_objc(return_value, [NSColor name]); \
	APPKIT_END \
}

APPKIT_SYSTEM_COLOR(labelColor)
APPKIT_SYSTEM_COLOR(secondaryLabelColor)
APPKIT_SYSTEM_COLOR(tertiaryLabelColor)
APPKIT_SYSTEM_COLOR(quaternaryLabelColor)
APPKIT_SYSTEM_COLOR(quinaryLabelColor)
APPKIT_SYSTEM_COLOR(textColor)
APPKIT_SYSTEM_COLOR(placeholderTextColor)
APPKIT_SYSTEM_COLOR(selectedTextColor)
APPKIT_SYSTEM_COLOR(textBackgroundColor)
APPKIT_SYSTEM_COLOR(selectedTextBackgroundColor)
APPKIT_SYSTEM_COLOR(unemphasizedSelectedTextBackgroundColor)
APPKIT_SYSTEM_COLOR(unemphasizedSelectedTextColor)
APPKIT_SYSTEM_COLOR(textInsertionPointColor)
APPKIT_SYSTEM_COLOR(headerTextColor)
APPKIT_SYSTEM_COLOR(windowFrameTextColor)
APPKIT_SYSTEM_COLOR(windowBackgroundColor)
APPKIT_SYSTEM_COLOR(underPageBackgroundColor)
APPKIT_SYSTEM_COLOR(controlBackgroundColor)
APPKIT_SYSTEM_COLOR(controlColor)
APPKIT_SYSTEM_COLOR(controlTextColor)
APPKIT_SYSTEM_COLOR(disabledControlTextColor)
APPKIT_SYSTEM_COLOR(selectedControlColor)
APPKIT_SYSTEM_COLOR(selectedControlTextColor)
APPKIT_SYSTEM_COLOR(alternateSelectedControlTextColor)
APPKIT_SYSTEM_COLOR(selectedMenuItemTextColor)
APPKIT_SYSTEM_COLOR(selectedContentBackgroundColor)
APPKIT_SYSTEM_COLOR(unemphasizedSelectedContentBackgroundColor)
APPKIT_SYSTEM_COLOR(keyboardFocusIndicatorColor)
APPKIT_SYSTEM_COLOR(findHighlightColor)
APPKIT_SYSTEM_COLOR(highlightColor)
APPKIT_SYSTEM_COLOR(shadowColor)
APPKIT_SYSTEM_COLOR(scrubberTexturedBackgroundColor)
APPKIT_SYSTEM_COLOR(systemFillColor)
APPKIT_SYSTEM_COLOR(secondarySystemFillColor)
APPKIT_SYSTEM_COLOR(tertiarySystemFillColor)
APPKIT_SYSTEM_COLOR(quaternarySystemFillColor)
APPKIT_SYSTEM_COLOR(quinarySystemFillColor)
APPKIT_SYSTEM_COLOR(systemRedColor)
APPKIT_SYSTEM_COLOR(systemGreenColor)
APPKIT_SYSTEM_COLOR(systemBlueColor)
APPKIT_SYSTEM_COLOR(systemOrangeColor)
APPKIT_SYSTEM_COLOR(systemYellowColor)
APPKIT_SYSTEM_COLOR(systemBrownColor)
APPKIT_SYSTEM_COLOR(systemPinkColor)
APPKIT_SYSTEM_COLOR(systemPurpleColor)
APPKIT_SYSTEM_COLOR(systemGrayColor)
APPKIT_SYSTEM_COLOR(systemTealColor)
APPKIT_SYSTEM_COLOR(systemIndigoColor)
APPKIT_SYSTEM_COLOR(systemMintColor)
APPKIT_SYSTEM_COLOR(systemCyanColor)

/* The component of the colour as it is: AppKit raises for a colour without RGB components (translated). */
#define APPKIT_COLOR_COMPONENT(name, sel) \
ZEND_METHOD(NSColor, name) \
{ \
	ZEND_PARSE_PARAMETERS_NONE(); \
	APPKIT_BEGIN \
		RETURN_DOUBLE([THIS_COLOR sel]); \
	APPKIT_END \
}

APPKIT_COLOR_COMPONENT(redComponent, redComponent)
APPKIT_COLOR_COMPONENT(greenComponent, greenComponent)
APPKIT_COLOR_COMPONENT(blueComponent, blueComponent)
APPKIT_COLOR_COMPONENT(alphaComponent, alphaComponent)

ZEND_METHOD(NSColor, CGColor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_cf(return_value, [THIS_COLOR CGColor]);
	APPKIT_END
}

ZEND_METHOD(NSColor, colorWithCGColor)
{
	zend_object *color;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(color, appkit_ce_CGColor)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColor colorWithCGColor:(CGColorRef) APPKIT_CF(color)]);
	APPKIT_END
}

ZEND_METHOD(NSColor, colorUsingColorSpace)
{
	zend_object *space;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(space, appkit_ce_NSColorSpace)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [THIS_COLOR colorUsingColorSpace:(NSColorSpace *) APPKIT_ID(space)]);
	APPKIT_END
}

#define THIS_COLOR_SPACE ((NSColorSpace *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(NSColorSpace, initWithCGColorSpace)
{
	zend_object *space;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(space, appkit_ce_CGColorSpace)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSColorSpace *made = [[NSColorSpace alloc] initWithCGColorSpace:(CGColorSpaceRef) APPKIT_CF(space)];
		if (made == nil) {
			RETVAL_NULL();
		} else {
			appkit_box_objc(return_value, made);
			[made release];
		}
	APPKIT_END
}

ZEND_METHOD(NSColorSpace, sRGBColorSpace)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColorSpace sRGBColorSpace]);
	APPKIT_END
}

ZEND_METHOD(NSColorSpace, displayP3ColorSpace)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSColorSpace displayP3ColorSpace]);
	APPKIT_END
}

ZEND_METHOD(NSColorSpace, localizedName)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		NSString *name = [THIS_COLOR_SPACE localizedName];
		if (name == nil) {
			RETVAL_NULL();
		} else {
			RETVAL_STRING([name UTF8String]);
		}
	APPKIT_END
}

ZEND_METHOD(NSColorSpace, CGColorSpace)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_box_cf(return_value, (CFTypeRef) [THIS_COLOR_SPACE CGColorSpace]);
	APPKIT_END
}
