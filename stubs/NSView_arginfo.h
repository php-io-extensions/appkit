/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: b1b27887d4b1c911c024c41d50d747c2754f62f9 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTrackingArea_initWithRectOptionsOwnerUserInfo, 0, 4, IS_STATIC, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, options, NSTrackingAreaOptions, MAY_BE_LONG, NULL)
	ZEND_ARG_OBJ_INFO(0, owner, NSObject, 1)
	ZEND_ARG_TYPE_INFO(0, userInfo, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTrackingArea_rect, 0, 0, NSRect, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_TYPE_MASK_EX(arginfo_class_NSTrackingArea_options, 0, 0, NSTrackingAreaOptions, MAY_BE_LONG)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTrackingArea_owner, 0, 0, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_initWithFrame, 0, 1, IS_STATIC, 0)
	ZEND_ARG_OBJ_INFO(0, frame, NSRect, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_frame arginfo_class_NSTrackingArea_rect

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setFrame, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, frame, NSRect, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setBoundsOrigin, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, newOrigin, NSPoint, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_alphaValue, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setAlphaValue, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, alphaValue, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_animator, 0, 0, IS_STATIC, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_identifier, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setIdentifier, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, identifier, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_toolTip arginfo_class_NSView_identifier

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setToolTip, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, toolTip, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_focusRingType, 0, 0, NSFocusRingType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setFocusRingType, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, focusRingType, NSFocusRingType, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_clipsToBounds, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setClipsToBounds, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, clipsToBounds, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_gestureRecognizers, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_addGestureRecognizer, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, gestureRecognizer, NSGestureRecognizer, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_removeGestureRecognizer arginfo_class_NSView_addGestureRecognizer

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_window, 0, 0, NSWindow, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_menu, 0, 0, NSMenu, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_superview, 0, 0, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_hitTest, 0, 1, NSView, 1)
	ZEND_ARG_OBJ_INFO(0, point, NSPoint, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_convertPointFromView, 0, 2, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, point, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, view, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_convertRectToView, 0, 2, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, view, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_addTrackingArea, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, trackingArea, NSTrackingArea, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_removeTrackingArea arginfo_class_NSView_addTrackingArea

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_addCursorRectCursor, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, object, NSCursor, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_addToolTipRectOwnerUserData, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, owner, NSObject, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_removeToolTip, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, tag, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_registeredDraggedTypes arginfo_class_NSView_gestureRecognizers

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_registerForDraggedTypes, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, newTypes, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_unregisterDraggedTypes, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_isFlipped arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_subviews arginfo_class_NSView_gestureRecognizers

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_addSubview, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, view, NSView, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_removeFromSuperview arginfo_class_NSView_unregisterDraggedTypes

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setNeedsDisplay, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_needsDisplay arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_isHidden arginfo_class_NSView_clipsToBounds

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setHidden, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, hidden, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_isHiddenOrHasHiddenAncestor arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_nextKeyView arginfo_class_NSView_superview

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setNextKeyView, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, nextKeyView, NSView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_contentHuggingPriorityForOrientation, 0, 1, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, orientation, NSLayoutConstraintOrientation, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setContentHuggingPriorityForOrientation, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, priority, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, orientation, NSLayoutConstraintOrientation, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_contentCompressionResistancePriorityForOrientation arginfo_class_NSView_contentHuggingPriorityForOrientation

#define arginfo_class_NSView_setContentCompressionResistancePriorityForOrientation arginfo_class_NSView_setContentHuggingPriorityForOrientation

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_fittingSize, 0, 0, NSSize, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_intrinsicContentSize arginfo_class_NSView_fittingSize

#define arginfo_class_NSView_layoutSubtreeIfNeeded arginfo_class_NSView_unregisterDraggedTypes

#define arginfo_class_NSView_visibleRect arginfo_class_NSTrackingArea_rect

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_scrollPoint, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, point, NSPoint, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_translatesAutoresizingMaskIntoConstraints arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setTranslatesAutoresizingMaskIntoConstraints arginfo_class_NSView_setNeedsDisplay

#define arginfo_class_NSView_wantsLayer arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setWantsLayer arginfo_class_NSView_setNeedsDisplay

#define arginfo_class_NSView_wantsExtendedDynamicRangeOpenGLSurface arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setWantsExtendedDynamicRangeOpenGLSurface arginfo_class_NSView_setNeedsDisplay

#define arginfo_class_NSView_wantsBestResolutionOpenGLSurface arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setWantsBestResolutionOpenGLSurface arginfo_class_NSView_setNeedsDisplay

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_layer, 0, 0, CALayer, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setLayer, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, CALayer, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_postsFrameChangedNotifications arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setPostsFrameChangedNotifications arginfo_class_NSView_setNeedsDisplay

#define arginfo_class_NSView_postsBoundsChangedNotifications arginfo_class_NSView_clipsToBounds

#define arginfo_class_NSView_setPostsBoundsChangedNotifications arginfo_class_NSView_setNeedsDisplay

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_widthAnchor, 0, 0, NSLayoutDimension, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_heightAnchor arginfo_class_NSView_widthAnchor

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_leadingAnchor, 0, 0, NSLayoutXAxisAnchor, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_trailingAnchor arginfo_class_NSView_leadingAnchor

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_topAnchor, 0, 0, NSLayoutYAxisAnchor, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_bottomAnchor arginfo_class_NSView_topAnchor

#define arginfo_class_NSView_centerXAnchor arginfo_class_NSView_leadingAnchor

#define arginfo_class_NSView_centerYAnchor arginfo_class_NSView_topAnchor

#define arginfo_class_NSView_bounds arginfo_class_NSTrackingArea_rect

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_convertRectToBacking, 0, 1, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_safeAreaRect arginfo_class_NSTrackingArea_rect

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_convertSizeToBacking, 0, 1, NSSize, 0)
	ZEND_ARG_OBJ_INFO(0, size, NSSize, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setNeedsDisplayInRect, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSView_displayIfNeeded arginfo_class_NSView_unregisterDraggedTypes

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_layerContentsRedrawPolicy, 0, 0, NSViewLayerContentsRedrawPolicy, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSView_setLayerContentsRedrawPolicy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, policy, NSViewLayerContentsRedrawPolicy, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSView_displayLinkWithTargetSelector, 0, 2, CADisplayLink, 0)
	ZEND_ARG_OBJ_INFO(0, target, NSObject, 0)
	ZEND_ARG_TYPE_INFO(0, selector, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSTrackingArea, initWithRectOptionsOwnerUserInfo);
ZEND_METHOD(NSTrackingArea, rect);
ZEND_METHOD(NSTrackingArea, options);
ZEND_METHOD(NSTrackingArea, owner);
ZEND_METHOD(NSView, initWithFrame);
ZEND_METHOD(NSView, frame);
ZEND_METHOD(NSView, setFrame);
ZEND_METHOD(NSView, setBoundsOrigin);
ZEND_METHOD(NSView, alphaValue);
ZEND_METHOD(NSView, setAlphaValue);
ZEND_METHOD(NSView, animator);
ZEND_METHOD(NSView, identifier);
ZEND_METHOD(NSView, setIdentifier);
ZEND_METHOD(NSView, toolTip);
ZEND_METHOD(NSView, setToolTip);
ZEND_METHOD(NSView, focusRingType);
ZEND_METHOD(NSView, setFocusRingType);
ZEND_METHOD(NSView, clipsToBounds);
ZEND_METHOD(NSView, setClipsToBounds);
ZEND_METHOD(NSView, gestureRecognizers);
ZEND_METHOD(NSView, addGestureRecognizer);
ZEND_METHOD(NSView, removeGestureRecognizer);
ZEND_METHOD(NSView, window);
ZEND_METHOD(NSView, menu);
ZEND_METHOD(NSView, superview);
ZEND_METHOD(NSView, hitTest);
ZEND_METHOD(NSView, convertPointFromView);
ZEND_METHOD(NSView, convertRectToView);
ZEND_METHOD(NSView, addTrackingArea);
ZEND_METHOD(NSView, removeTrackingArea);
ZEND_METHOD(NSView, addCursorRectCursor);
ZEND_METHOD(NSView, addToolTipRectOwnerUserData);
ZEND_METHOD(NSView, removeToolTip);
ZEND_METHOD(NSView, registeredDraggedTypes);
ZEND_METHOD(NSView, registerForDraggedTypes);
ZEND_METHOD(NSView, unregisterDraggedTypes);
ZEND_METHOD(NSView, isFlipped);
ZEND_METHOD(NSView, subviews);
ZEND_METHOD(NSView, addSubview);
ZEND_METHOD(NSView, removeFromSuperview);
ZEND_METHOD(NSView, setNeedsDisplay);
ZEND_METHOD(NSView, needsDisplay);
ZEND_METHOD(NSView, isHidden);
ZEND_METHOD(NSView, setHidden);
ZEND_METHOD(NSView, isHiddenOrHasHiddenAncestor);
ZEND_METHOD(NSView, nextKeyView);
ZEND_METHOD(NSView, setNextKeyView);
ZEND_METHOD(NSView, contentHuggingPriorityForOrientation);
ZEND_METHOD(NSView, setContentHuggingPriorityForOrientation);
ZEND_METHOD(NSView, contentCompressionResistancePriorityForOrientation);
ZEND_METHOD(NSView, setContentCompressionResistancePriorityForOrientation);
ZEND_METHOD(NSView, fittingSize);
ZEND_METHOD(NSView, intrinsicContentSize);
ZEND_METHOD(NSView, layoutSubtreeIfNeeded);
ZEND_METHOD(NSView, visibleRect);
ZEND_METHOD(NSView, scrollPoint);
ZEND_METHOD(NSView, translatesAutoresizingMaskIntoConstraints);
ZEND_METHOD(NSView, setTranslatesAutoresizingMaskIntoConstraints);
ZEND_METHOD(NSView, wantsLayer);
ZEND_METHOD(NSView, setWantsLayer);
ZEND_METHOD(NSView, wantsExtendedDynamicRangeOpenGLSurface);
ZEND_METHOD(NSView, setWantsExtendedDynamicRangeOpenGLSurface);
ZEND_METHOD(NSView, wantsBestResolutionOpenGLSurface);
ZEND_METHOD(NSView, setWantsBestResolutionOpenGLSurface);
ZEND_METHOD(NSView, layer);
ZEND_METHOD(NSView, setLayer);
ZEND_METHOD(NSView, postsFrameChangedNotifications);
ZEND_METHOD(NSView, setPostsFrameChangedNotifications);
ZEND_METHOD(NSView, postsBoundsChangedNotifications);
ZEND_METHOD(NSView, setPostsBoundsChangedNotifications);
ZEND_METHOD(NSView, widthAnchor);
ZEND_METHOD(NSView, heightAnchor);
ZEND_METHOD(NSView, leadingAnchor);
ZEND_METHOD(NSView, trailingAnchor);
ZEND_METHOD(NSView, topAnchor);
ZEND_METHOD(NSView, bottomAnchor);
ZEND_METHOD(NSView, centerXAnchor);
ZEND_METHOD(NSView, centerYAnchor);
ZEND_METHOD(NSView, bounds);
ZEND_METHOD(NSView, convertRectToBacking);
ZEND_METHOD(NSView, safeAreaRect);
ZEND_METHOD(NSView, convertSizeToBacking);
ZEND_METHOD(NSView, setNeedsDisplayInRect);
ZEND_METHOD(NSView, displayIfNeeded);
ZEND_METHOD(NSView, layerContentsRedrawPolicy);
ZEND_METHOD(NSView, setLayerContentsRedrawPolicy);
ZEND_METHOD(NSView, displayLinkWithTargetSelector);

static const zend_function_entry class_NSTrackingArea_methods[] = {
	ZEND_ME(NSTrackingArea, initWithRectOptionsOwnerUserInfo, arginfo_class_NSTrackingArea_initWithRectOptionsOwnerUserInfo, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSTrackingArea, rect, arginfo_class_NSTrackingArea_rect, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTrackingArea, options, arginfo_class_NSTrackingArea_options, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTrackingArea, owner, arginfo_class_NSTrackingArea_owner, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSView_methods[] = {
	ZEND_ME(NSView, initWithFrame, arginfo_class_NSView_initWithFrame, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSView, frame, arginfo_class_NSView_frame, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setFrame, arginfo_class_NSView_setFrame, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setBoundsOrigin, arginfo_class_NSView_setBoundsOrigin, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, alphaValue, arginfo_class_NSView_alphaValue, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setAlphaValue, arginfo_class_NSView_setAlphaValue, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, animator, arginfo_class_NSView_animator, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, identifier, arginfo_class_NSView_identifier, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setIdentifier, arginfo_class_NSView_setIdentifier, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, toolTip, arginfo_class_NSView_toolTip, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setToolTip, arginfo_class_NSView_setToolTip, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, focusRingType, arginfo_class_NSView_focusRingType, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setFocusRingType, arginfo_class_NSView_setFocusRingType, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, clipsToBounds, arginfo_class_NSView_clipsToBounds, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setClipsToBounds, arginfo_class_NSView_setClipsToBounds, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, gestureRecognizers, arginfo_class_NSView_gestureRecognizers, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, addGestureRecognizer, arginfo_class_NSView_addGestureRecognizer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, removeGestureRecognizer, arginfo_class_NSView_removeGestureRecognizer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, window, arginfo_class_NSView_window, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, menu, arginfo_class_NSView_menu, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, superview, arginfo_class_NSView_superview, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, hitTest, arginfo_class_NSView_hitTest, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, convertPointFromView, arginfo_class_NSView_convertPointFromView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, convertRectToView, arginfo_class_NSView_convertRectToView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, addTrackingArea, arginfo_class_NSView_addTrackingArea, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, removeTrackingArea, arginfo_class_NSView_removeTrackingArea, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, addCursorRectCursor, arginfo_class_NSView_addCursorRectCursor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, addToolTipRectOwnerUserData, arginfo_class_NSView_addToolTipRectOwnerUserData, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, removeToolTip, arginfo_class_NSView_removeToolTip, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, registeredDraggedTypes, arginfo_class_NSView_registeredDraggedTypes, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, registerForDraggedTypes, arginfo_class_NSView_registerForDraggedTypes, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, unregisterDraggedTypes, arginfo_class_NSView_unregisterDraggedTypes, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, isFlipped, arginfo_class_NSView_isFlipped, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, subviews, arginfo_class_NSView_subviews, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, addSubview, arginfo_class_NSView_addSubview, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, removeFromSuperview, arginfo_class_NSView_removeFromSuperview, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setNeedsDisplay, arginfo_class_NSView_setNeedsDisplay, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, needsDisplay, arginfo_class_NSView_needsDisplay, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, isHidden, arginfo_class_NSView_isHidden, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setHidden, arginfo_class_NSView_setHidden, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, isHiddenOrHasHiddenAncestor, arginfo_class_NSView_isHiddenOrHasHiddenAncestor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, nextKeyView, arginfo_class_NSView_nextKeyView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setNextKeyView, arginfo_class_NSView_setNextKeyView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, contentHuggingPriorityForOrientation, arginfo_class_NSView_contentHuggingPriorityForOrientation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setContentHuggingPriorityForOrientation, arginfo_class_NSView_setContentHuggingPriorityForOrientation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, contentCompressionResistancePriorityForOrientation, arginfo_class_NSView_contentCompressionResistancePriorityForOrientation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setContentCompressionResistancePriorityForOrientation, arginfo_class_NSView_setContentCompressionResistancePriorityForOrientation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, fittingSize, arginfo_class_NSView_fittingSize, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, intrinsicContentSize, arginfo_class_NSView_intrinsicContentSize, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, layoutSubtreeIfNeeded, arginfo_class_NSView_layoutSubtreeIfNeeded, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, visibleRect, arginfo_class_NSView_visibleRect, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, scrollPoint, arginfo_class_NSView_scrollPoint, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, translatesAutoresizingMaskIntoConstraints, arginfo_class_NSView_translatesAutoresizingMaskIntoConstraints, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setTranslatesAutoresizingMaskIntoConstraints, arginfo_class_NSView_setTranslatesAutoresizingMaskIntoConstraints, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, wantsLayer, arginfo_class_NSView_wantsLayer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setWantsLayer, arginfo_class_NSView_setWantsLayer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, wantsExtendedDynamicRangeOpenGLSurface, arginfo_class_NSView_wantsExtendedDynamicRangeOpenGLSurface, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setWantsExtendedDynamicRangeOpenGLSurface, arginfo_class_NSView_setWantsExtendedDynamicRangeOpenGLSurface, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, wantsBestResolutionOpenGLSurface, arginfo_class_NSView_wantsBestResolutionOpenGLSurface, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setWantsBestResolutionOpenGLSurface, arginfo_class_NSView_setWantsBestResolutionOpenGLSurface, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, layer, arginfo_class_NSView_layer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setLayer, arginfo_class_NSView_setLayer, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, postsFrameChangedNotifications, arginfo_class_NSView_postsFrameChangedNotifications, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setPostsFrameChangedNotifications, arginfo_class_NSView_setPostsFrameChangedNotifications, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, postsBoundsChangedNotifications, arginfo_class_NSView_postsBoundsChangedNotifications, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setPostsBoundsChangedNotifications, arginfo_class_NSView_setPostsBoundsChangedNotifications, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, widthAnchor, arginfo_class_NSView_widthAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, heightAnchor, arginfo_class_NSView_heightAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, leadingAnchor, arginfo_class_NSView_leadingAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, trailingAnchor, arginfo_class_NSView_trailingAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, topAnchor, arginfo_class_NSView_topAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, bottomAnchor, arginfo_class_NSView_bottomAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, centerXAnchor, arginfo_class_NSView_centerXAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, centerYAnchor, arginfo_class_NSView_centerYAnchor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, bounds, arginfo_class_NSView_bounds, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, convertRectToBacking, arginfo_class_NSView_convertRectToBacking, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, safeAreaRect, arginfo_class_NSView_safeAreaRect, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, convertSizeToBacking, arginfo_class_NSView_convertSizeToBacking, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setNeedsDisplayInRect, arginfo_class_NSView_setNeedsDisplayInRect, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, displayIfNeeded, arginfo_class_NSView_displayIfNeeded, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, layerContentsRedrawPolicy, arginfo_class_NSView_layerContentsRedrawPolicy, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, setLayerContentsRedrawPolicy, arginfo_class_NSView_setLayerContentsRedrawPolicy, ZEND_ACC_PUBLIC)
	ZEND_ME(NSView, displayLinkWithTargetSelector, arginfo_class_NSView_displayLinkWithTargetSelector, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSViewLayerContentsRedrawPolicy(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSViewLayerContentsRedrawPolicy", IS_LONG, NULL);

	zval enum_case_NEVER_value;
	ZVAL_LONG(&enum_case_NEVER_value, 0);
	zend_enum_add_case_cstr(class_entry, "NEVER", &enum_case_NEVER_value);

	zval enum_case_ON_SET_NEEDS_DISPLAY_value;
	ZVAL_LONG(&enum_case_ON_SET_NEEDS_DISPLAY_value, 1);
	zend_enum_add_case_cstr(class_entry, "ON_SET_NEEDS_DISPLAY", &enum_case_ON_SET_NEEDS_DISPLAY_value);

	zval enum_case_DURING_VIEW_RESIZE_value;
	ZVAL_LONG(&enum_case_DURING_VIEW_RESIZE_value, 2);
	zend_enum_add_case_cstr(class_entry, "DURING_VIEW_RESIZE", &enum_case_DURING_VIEW_RESIZE_value);

	zval enum_case_BEFORE_VIEW_RESIZE_value;
	ZVAL_LONG(&enum_case_BEFORE_VIEW_RESIZE_value, 3);
	zend_enum_add_case_cstr(class_entry, "BEFORE_VIEW_RESIZE", &enum_case_BEFORE_VIEW_RESIZE_value);

	zval enum_case_CROSSFADE_value;
	ZVAL_LONG(&enum_case_CROSSFADE_value, 4);
	zend_enum_add_case_cstr(class_entry, "CROSSFADE", &enum_case_CROSSFADE_value);

	return class_entry;
}

static zend_class_entry *register_class_NSFocusRingType(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSFocusRingType", IS_LONG, NULL);

	zval enum_case_DEFAULT_value;
	ZVAL_LONG(&enum_case_DEFAULT_value, 0);
	zend_enum_add_case_cstr(class_entry, "DEFAULT", &enum_case_DEFAULT_value);

	zval enum_case_NONE_value;
	ZVAL_LONG(&enum_case_NONE_value, 1);
	zend_enum_add_case_cstr(class_entry, "NONE", &enum_case_NONE_value);

	zval enum_case_EXTERIOR_value;
	ZVAL_LONG(&enum_case_EXTERIOR_value, 2);
	zend_enum_add_case_cstr(class_entry, "EXTERIOR", &enum_case_EXTERIOR_value);

	return class_entry;
}

static zend_class_entry *register_class_NSTrackingAreaOptions(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("NSTrackingAreaOptions", IS_LONG, NULL);

	zval enum_case_MOUSE_ENTERED_AND_EXITED_value;
	ZVAL_LONG(&enum_case_MOUSE_ENTERED_AND_EXITED_value, 0x1);
	zend_enum_add_case_cstr(class_entry, "MOUSE_ENTERED_AND_EXITED", &enum_case_MOUSE_ENTERED_AND_EXITED_value);

	zval enum_case_MOUSE_MOVED_value;
	ZVAL_LONG(&enum_case_MOUSE_MOVED_value, 0x2);
	zend_enum_add_case_cstr(class_entry, "MOUSE_MOVED", &enum_case_MOUSE_MOVED_value);

	zval enum_case_CURSOR_UPDATE_value;
	ZVAL_LONG(&enum_case_CURSOR_UPDATE_value, 0x4);
	zend_enum_add_case_cstr(class_entry, "CURSOR_UPDATE", &enum_case_CURSOR_UPDATE_value);

	zval enum_case_ACTIVE_WHEN_FIRST_RESPONDER_value;
	ZVAL_LONG(&enum_case_ACTIVE_WHEN_FIRST_RESPONDER_value, 0x10);
	zend_enum_add_case_cstr(class_entry, "ACTIVE_WHEN_FIRST_RESPONDER", &enum_case_ACTIVE_WHEN_FIRST_RESPONDER_value);

	zval enum_case_ACTIVE_IN_KEY_WINDOW_value;
	ZVAL_LONG(&enum_case_ACTIVE_IN_KEY_WINDOW_value, 0x20);
	zend_enum_add_case_cstr(class_entry, "ACTIVE_IN_KEY_WINDOW", &enum_case_ACTIVE_IN_KEY_WINDOW_value);

	zval enum_case_ACTIVE_IN_ACTIVE_APP_value;
	ZVAL_LONG(&enum_case_ACTIVE_IN_ACTIVE_APP_value, 0x40);
	zend_enum_add_case_cstr(class_entry, "ACTIVE_IN_ACTIVE_APP", &enum_case_ACTIVE_IN_ACTIVE_APP_value);

	zval enum_case_ACTIVE_ALWAYS_value;
	ZVAL_LONG(&enum_case_ACTIVE_ALWAYS_value, 0x80);
	zend_enum_add_case_cstr(class_entry, "ACTIVE_ALWAYS", &enum_case_ACTIVE_ALWAYS_value);

	zval enum_case_ASSUME_INSIDE_value;
	ZVAL_LONG(&enum_case_ASSUME_INSIDE_value, 0x100);
	zend_enum_add_case_cstr(class_entry, "ASSUME_INSIDE", &enum_case_ASSUME_INSIDE_value);

	zval enum_case_IN_VISIBLE_RECT_value;
	ZVAL_LONG(&enum_case_IN_VISIBLE_RECT_value, 0x200);
	zend_enum_add_case_cstr(class_entry, "IN_VISIBLE_RECT", &enum_case_IN_VISIBLE_RECT_value);

	zval enum_case_ENABLED_DURING_MOUSE_DRAG_value;
	ZVAL_LONG(&enum_case_ENABLED_DURING_MOUSE_DRAG_value, 0x400);
	zend_enum_add_case_cstr(class_entry, "ENABLED_DURING_MOUSE_DRAG", &enum_case_ENABLED_DURING_MOUSE_DRAG_value);

	return class_entry;
}

static zend_class_entry *register_class_NSTrackingArea(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSTrackingArea", class_NSTrackingArea_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSView(zend_class_entry *class_entry_NSResponder)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSView", class_NSView_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSResponder, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
