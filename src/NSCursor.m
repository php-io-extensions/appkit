#include "runtime.h"
#include "../stubs/NSCursor_arginfo.h"

_Static_assert(NSCursorFrameResizePositionTop == 1 && NSCursorFrameResizePositionLeft == 2 && NSCursorFrameResizePositionBottom == 4
	&& NSCursorFrameResizePositionRight == 8 && NSCursorFrameResizePositionTopLeft == 3 && NSCursorFrameResizePositionTopRight == 9
	&& NSCursorFrameResizePositionBottomLeft == 6 && NSCursorFrameResizePositionBottomRight == 12, "NSCursorFrameResizePosition values moved");
_Static_assert(NSCursorFrameResizeDirectionsInward == 1 && NSCursorFrameResizeDirectionsOutward == 2 && NSCursorFrameResizeDirectionsAll == 3,
	"NSCursorFrameResizeDirections values moved");

void appkit_register_NSCursor(void)
{
	appkit_ce_NSCursorFrameResizePosition = register_class_NSCursorFrameResizePosition();
	appkit_ce_NSCursorFrameResizeDirections = register_class_NSCursorFrameResizeDirections();
	appkit_ce_NSCursor = register_class_NSCursor(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSCursor);
	appkit_map_objc_class("NSCursor", appkit_ce_NSCursor);
}

#define THIS_CURSOR ((NSCursor *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

#define APPKIT_CURSOR_CLASS_GET(name) \
ZEND_METHOD(NSCursor, name) \
{ \
	ZEND_PARSE_PARAMETERS_NONE(); \
	APPKIT_BEGIN \
		appkit_box_objc(return_value, [NSCursor name]); \
	APPKIT_END \
}

APPKIT_CURSOR_CLASS_GET(currentCursor)
APPKIT_CURSOR_CLASS_GET(arrowCursor)
APPKIT_CURSOR_CLASS_GET(IBeamCursor)
APPKIT_CURSOR_CLASS_GET(pointingHandCursor)
APPKIT_CURSOR_CLASS_GET(crosshairCursor)
APPKIT_CURSOR_CLASS_GET(openHandCursor)
APPKIT_CURSOR_CLASS_GET(closedHandCursor)
APPKIT_CURSOR_CLASS_GET(operationNotAllowedCursor)
APPKIT_CURSOR_CLASS_GET(resizeLeftRightCursor)
APPKIT_CURSOR_CLASS_GET(resizeUpDownCursor)

ZEND_METHOD(NSCursor, frameResizeCursorFromPositionInDirections)
{
	zend_object *position, *directions_case = NULL;
	zend_long directions_long = 0;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(position, appkit_ce_NSCursorFrameResizePosition)
		Z_PARAM_OBJ_OF_CLASS_OR_LONG(directions_case, appkit_ce_NSCursorFrameResizeDirections, directions_long)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSCursor frameResizeCursorFromPosition:(NSCursorFrameResizePosition) appkit_enum_value(position, 0)
			inDirections:(NSCursorFrameResizeDirections) appkit_enum_value(directions_case, directions_long)]);
	APPKIT_END
}

ZEND_METHOD(NSCursor, set)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		[THIS_CURSOR set];
	APPKIT_END
}

ZEND_METHOD(NSCursor, push)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		[THIS_CURSOR push];
	APPKIT_END
}

ZEND_METHOD(NSCursor, pop)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		[NSCursor pop];
	APPKIT_END
}
