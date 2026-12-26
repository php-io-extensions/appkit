/*
 * What a drag carries, as AppKit hands it to a drag destination. NSDraggingInfo is a protocol:
 * appkit_box_objc() boxes an object that conforms to it as the PHP class of that name.
 */

#include "runtime.h"
#include "controls.h"
#include "../stubs/NSDragging_arginfo.h"

_Static_assert(NSDragOperationNone == 0 && NSDragOperationCopy == 1 && NSDragOperationLink == 2 && NSDragOperationGeneric == 4
	&& NSDragOperationPrivate == 8 && NSDragOperationMove == 16 && NSDragOperationDelete == 32 && (NSInteger) NSDragOperationEvery == -1,
	"NSDragOperation values moved");

void appkit_register_NSDragging(void)
{
	appkit_ce_NSDragOperation = register_class_NSDragOperation();
	appkit_ce_NSDraggingInfo = register_class_NSDraggingInfo(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSDraggingInfo);
}

#define THIS_DRAG ((id<NSDraggingInfo>) APPKIT_ID(Z_OBJ_P(ZEND_THIS)))

ANY_METHOD(NSDraggingInfo, draggingSourceOperationMask, PARSE_NONE, RETURN_LONG((zend_long) [THIS_DRAG draggingSourceOperationMask]);)
ANY_METHOD(NSDraggingInfo, draggingLocation, PARSE_NONE, appkit_return_point(return_value, [THIS_DRAG draggingLocation]);)
ANY_METHOD(NSDraggingInfo, draggingPasteboard, PARSE_NONE, appkit_box_objc(return_value, [THIS_DRAG draggingPasteboard]);)
ANY_METHOD(NSDraggingInfo, setNumberOfValidItemsForDrop, PARSE_LONG, [THIS_DRAG setNumberOfValidItemsForDrop:(NSInteger) v];)
