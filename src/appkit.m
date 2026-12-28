/*
 * appkit: 1:1 bindings of AppKit and the CoreFoundation run-loop API AppKit
 * runs on, as PHP classes named after their native counterparts.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "ext/spl/spl_exceptions.h"

#import <AppKit/AppKit.h>

#include "../stubs/appkit_arginfo.h"

ZEND_DECLARE_MODULE_GLOBALS(appkit)

zend_class_entry *appkit_ce_AppKitException;
zend_class_entry *appkit_ce_NSObject;
zend_class_entry *appkit_ce_NSResponder;
zend_class_entry *appkit_ce_NSApplication;
zend_class_entry *appkit_ce_NSApplicationActivationPolicy;
zend_class_entry *appkit_ce_NSApplicationTerminateReply;
zend_class_entry *appkit_ce_NSRequestUserAttentionType;
zend_class_entry *appkit_ce_NSEvent;
zend_class_entry *appkit_ce_NSEventType;
zend_class_entry *appkit_ce_NSEventMask;
zend_class_entry *appkit_ce_NSEventModifierFlags;
zend_class_entry *appkit_ce_NSDate;
zend_class_entry *appkit_ce_NSTimer;
zend_class_entry *appkit_ce_NSAnimationContext;
zend_class_entry *appkit_ce_NSError;
zend_class_entry *appkit_ce_NSPoint;
zend_class_entry *appkit_ce_CFType;
zend_class_entry *appkit_ce_CFAllocator;
zend_class_entry *appkit_ce_CFRunLoop;
zend_class_entry *appkit_ce_CFRunLoopRunResult;
zend_class_entry *appkit_ce_CFRunLoopSource;
zend_class_entry *appkit_ce_CFRunLoopObserver;
zend_class_entry *appkit_ce_CFFileDescriptor;
zend_class_entry *appkit_ce_CFData;
zend_class_entry *appkit_ce_CFRange;
zend_class_entry *appkit_ce_CGDataProvider;
zend_class_entry *appkit_ce_CGColorSpace;
zend_class_entry *appkit_ce_CGColor;
zend_class_entry *appkit_ce_CGImage;
zend_class_entry *appkit_ce_NSSize;
zend_class_entry *appkit_ce_NSRect;
zend_class_entry *appkit_ce_CALayer;
zend_class_entry *appkit_ce_CACornerMask;
zend_class_entry *appkit_ce_CAAutoresizingMask;
zend_class_entry *appkit_ce_CATransaction;
zend_class_entry *appkit_ce_NSView;
zend_class_entry *appkit_ce_NSWindow;
zend_class_entry *appkit_ce_NSWindowStyleMask;
zend_class_entry *appkit_ce_NSBackingStoreType;
zend_class_entry *appkit_ce_NSMenu;
zend_class_entry *appkit_ce_NSMenuItem;
zend_class_entry *appkit_ce_NSControlStateValue;
zend_class_entry *appkit_ce_ObjCDelegate;
zend_class_entry *appkit_ce_ObjCTarget;
zend_class_entry *appkit_ce_ObjCObserver;
zend_class_entry *appkit_ce_ObjCOpenGLView;
zend_class_entry *appkit_ce_NSOpenGLPixelFormat;
zend_class_entry *appkit_ce_NSOpenGLContext;
zend_class_entry *appkit_ce_NSOpenGLView;
zend_class_entry *appkit_ce_NSNotification;
zend_class_entry *appkit_ce_NSNotificationCenter;
zend_class_entry *appkit_ce_NSOperationQueue;
zend_class_entry *appkit_ce_NSCell;
zend_class_entry *appkit_ce_NSURL;
zend_class_entry *appkit_ce_NSFileManager;
zend_class_entry *appkit_ce_NSURLRequest;
zend_class_entry *appkit_ce_WKNavigation;
zend_class_entry *appkit_ce_WKWebViewConfiguration;
zend_class_entry *appkit_ce_WKWebView;
zend_class_entry *appkit_ce_WKUserScriptInjectionTime;
zend_class_entry *appkit_ce_WKUserScript;
zend_class_entry *appkit_ce_WKUserContentController;
zend_class_entry *appkit_ce_WKScriptMessage;
zend_class_entry *appkit_ce_NSEdgeInsets;
zend_class_entry *appkit_ce_NSLayoutAnchor;
zend_class_entry *appkit_ce_NSLayoutDimension;
zend_class_entry *appkit_ce_NSLayoutXAxisAnchor;
zend_class_entry *appkit_ce_NSLayoutYAxisAnchor;
zend_class_entry *appkit_ce_NSLayoutConstraint;
zend_class_entry *appkit_ce_NSColor;
zend_class_entry *appkit_ce_NSColorSpace;
zend_class_entry *appkit_ce_NSFont;
zend_class_entry *appkit_ce_NSFontManager;
zend_class_entry *appkit_ce_NSUserInterfaceLayoutOrientation;
zend_class_entry *appkit_ce_NSLayoutConstraintOrientation;
zend_class_entry *appkit_ce_NSStackViewGravity;
zend_class_entry *appkit_ce_NSLayoutAttribute;
zend_class_entry *appkit_ce_NSStackViewDistribution;
zend_class_entry *appkit_ce_NSStackView;
zend_class_entry *appkit_ce_NSGridCellPlacement;
zend_class_entry *appkit_ce_NSRange;
zend_class_entry *appkit_ce_NSGridView;
zend_class_entry *appkit_ce_NSGridCell;
zend_class_entry *appkit_ce_NSGridRow;
zend_class_entry *appkit_ce_NSGridColumn;
zend_class_entry *appkit_ce_NSTextAlignment;
zend_class_entry *appkit_ce_NSLineBreakMode;
zend_class_entry *appkit_ce_NSControl;
zend_class_entry *appkit_ce_NSTextField;
zend_class_entry *appkit_ce_NSSecureTextField;
zend_class_entry *appkit_ce_NSSearchField;
zend_class_entry *appkit_ce_NSButtonType;
zend_class_entry *appkit_ce_NSButton;
zend_class_entry *appkit_ce_NSSwitch;
zend_class_entry *appkit_ce_NSSegmentedControl;
zend_class_entry *appkit_ce_NSIndexPath;
zend_class_entry *appkit_ce_NSArray;
zend_class_entry *appkit_ce_NSMutableArray;
zend_class_entry *appkit_ce_NSToolbar;
zend_class_entry *appkit_ce_NSToolbarItem;
zend_class_entry *appkit_ce_NSMenuToolbarItem;
zend_class_entry *appkit_ce_NSToolbarDisplayMode;
zend_class_entry *appkit_ce_NSWindowToolbarStyle;
zend_class_entry *appkit_ce_NSCollectionViewLayout;
zend_class_entry *appkit_ce_NSCollectionViewFlowLayout;
zend_class_entry *appkit_ce_NSCollectionViewItem;
zend_class_entry *appkit_ce_NSCollectionView;
zend_class_entry *appkit_ce_NSSegmentSwitchTracking;
zend_class_entry *appkit_ce_NSSegmentStyle;
zend_class_entry *appkit_ce_NSSegmentDistribution;
zend_class_entry *appkit_ce_NSSlider;
zend_class_entry *appkit_ce_NSPopUpButton;
zend_class_entry *appkit_ce_NSCellImagePosition;
zend_class_entry *appkit_ce_NSBezelStyle;
zend_class_entry *appkit_ce_NSComboBox;
zend_class_entry *appkit_ce_NSControlSize;
zend_class_entry *appkit_ce_NSScrollerStyle;
zend_class_entry *appkit_ce_NSScrollerPart;
zend_class_entry *appkit_ce_NSScroller;
zend_class_entry *appkit_ce_NSTrackingAreaOptions;
zend_class_entry *appkit_ce_NSTrackingArea;
zend_class_entry *appkit_ce_NSEventPhase;
zend_class_entry *appkit_ce_NSWindowOrderingMode;
zend_class_entry *appkit_ce_NSDatePickerStyle;
zend_class_entry *appkit_ce_NSDatePickerMode;
zend_class_entry *appkit_ce_NSTimeZone;
zend_class_entry *appkit_ce_NSDatePicker;
zend_class_entry *appkit_ce_NSProgressIndicatorStyle;
zend_class_entry *appkit_ce_NSProgressIndicator;
zend_class_entry *appkit_ce_NSImage;
zend_class_entry *appkit_ce_NSImageRep;
zend_class_entry *appkit_ce_NSBitmapImageRep;
zend_class_entry *appkit_ce_NSAttributedString;
zend_class_entry *appkit_ce_NSParagraphStyle;
zend_class_entry *appkit_ce_NSMutableParagraphStyle;
zend_class_entry *appkit_ce_NSWorkspace;
zend_class_entry *appkit_ce_NSPanel;
zend_class_entry *appkit_ce_NSAlert;
zend_class_entry *appkit_ce_NSSavePanel;
zend_class_entry *appkit_ce_NSOpenPanel;
zend_class_entry *appkit_ce_NSPasteboard;
zend_class_entry *appkit_ce_NSDragOperation;
zend_class_entry *appkit_ce_NSDraggingInfo;
zend_class_entry *appkit_ce_NSAppearance;
zend_class_entry *appkit_ce_NSAlertStyle;
zend_class_entry *appkit_ce_UTType;
zend_class_entry *appkit_ce_NSImageScaling;
zend_class_entry *appkit_ce_NSImageView;
zend_class_entry *appkit_ce_NSBoxType;
zend_class_entry *appkit_ce_NSBox;
zend_class_entry *appkit_ce_NSScrollView;
zend_class_entry *appkit_ce_NSSplitViewDividerStyle;
zend_class_entry *appkit_ce_NSTabPosition;
zend_class_entry *appkit_ce_NSTabViewBorderType;
zend_class_entry *appkit_ce_NSSplitView;
zend_class_entry *appkit_ce_NSTabView;
zend_class_entry *appkit_ce_NSTabViewItem;
zend_class_entry *appkit_ce_NSTextView;
zend_class_entry *appkit_ce_NSMutableAttributedString;
zend_class_entry *appkit_ce_NSTextStorage;
zend_class_entry *appkit_ce_NSTextBlock;
zend_class_entry *appkit_ce_NSTextBlockValueType;
zend_class_entry *appkit_ce_NSTextBlockDimension;
zend_class_entry *appkit_ce_NSClipView;
zend_class_entry *appkit_ce_NSTextContainer;
zend_class_entry *appkit_ce_NSLayoutManager;
zend_class_entry *appkit_ce_NSIndexSet;
zend_class_entry *appkit_ce_NSMutableIndexSet;
zend_class_entry *appkit_ce_NSTableColumn;
zend_class_entry *appkit_ce_NSTableHeaderView;
zend_class_entry *appkit_ce_NSTableCellView;
zend_class_entry *appkit_ce_NSTableView;
zend_class_entry *appkit_ce_NSOutlineView;
zend_class_entry *appkit_ce_NSString;
zend_class_entry *appkit_ce_NSNumber;
zend_class_entry *appkit_ce_NSWindowCollectionBehavior;
zend_class_entry *appkit_ce_NSWindowTitleVisibility;
zend_class_entry *appkit_ce_NSWindowOcclusionState;
zend_class_entry *appkit_ce_NSViewLayerContentsRedrawPolicy;
zend_class_entry *appkit_ce_NSFocusRingType;
zend_class_entry *appkit_ce_NSCursor;
zend_class_entry *appkit_ce_NSCursorFrameResizePosition;
zend_class_entry *appkit_ce_NSCursorFrameResizeDirections;
zend_class_entry *appkit_ce_NSGestureRecognizer;
zend_class_entry *appkit_ce_NSClickGestureRecognizer;
zend_class_entry *appkit_ce_NSGestureRecognizerState;
zend_class_entry *appkit_ce_CAMediaTimingFunction;
zend_class_entry *appkit_ce_CAAnimation;
zend_class_entry *appkit_ce_CAPropertyAnimation;
zend_class_entry *appkit_ce_CABasicAnimation;
zend_class_entry *appkit_ce_NSScreen;
zend_class_entry *appkit_ce_CGDisplayMode;
zend_class_entry *appkit_ce_CGDisplay;
zend_class_entry *appkit_ce_CGInterpolationQuality;
zend_class_entry *appkit_ce_CGBlendMode;
zend_class_entry *appkit_ce_CGLineCap;
zend_class_entry *appkit_ce_CGLineJoin;
zend_class_entry *appkit_ce_CGAffineTransform;
zend_class_entry *appkit_ce_CGPath;
zend_class_entry *appkit_ce_CGGradient;
zend_class_entry *appkit_ce_CGFont;
zend_class_entry *appkit_ce_CTFont;
zend_class_entry *appkit_ce_CTFontDescriptor;
zend_class_entry *appkit_ce_CTLine;
zend_class_entry *appkit_ce_CTFramesetter;
zend_class_entry *appkit_ce_CTFrame;
zend_class_entry *appkit_ce_CGTextDrawingMode;
zend_class_entry *appkit_ce_CGBitmapContext;
zend_class_entry *appkit_ce_IOSurface;
zend_class_entry *appkit_ce_CGContext;
zend_class_entry *appkit_ce_NSGraphicsContext;
zend_class_entry *appkit_ce_CAFrameRateRange;
zend_class_entry *appkit_ce_CADisplayLink;
zend_class_entry *appkit_ce_NSRunLoop;
zend_class_entry *appkit_ce_NSActivityOptions;
zend_class_entry *appkit_ce_NSProcessInfo;
zend_class_entry *appkit_ce_NSLocale;
zend_class_entry *appkit_ce_NSDateFormatter;
zend_class_entry *appkit_ce_IOPMAssertion;
zend_class_entry *appkit_ce_NSOpenGLContextParameter;
zend_class_entry *appkit_ce_ObjCDrawView;
zend_class_entry *appkit_ce_ObjCStageWindow;
zend_class_entry *appkit_ce_ObjCClipView;
zend_class_entry *appkit_ce_ObjCKeyWindow;
zend_class_entry *appkit_ce_ObjCFocusView;
zend_class_entry *appkit_ce_CGEventType;
zend_class_entry *appkit_ce_CGMouseButton;
zend_class_entry *appkit_ce_CGScrollEventUnit;
zend_class_entry *appkit_ce_CGEvent;
zend_class_entry *appkit_ce_CGEventSourceStateID;
zend_class_entry *appkit_ce_CGEventSource;
zend_class_entry *appkit_ce_GCControllerPlayerIndex;
zend_class_entry *appkit_ce_GCController;
zend_class_entry *appkit_ce_GCPhysicalInputProfile;
zend_class_entry *appkit_ce_GCExtendedGamepad;
zend_class_entry *appkit_ce_GCMicroGamepad;
zend_class_entry *appkit_ce_GCControllerElement;
zend_class_entry *appkit_ce_GCControllerButtonInput;
zend_class_entry *appkit_ce_GCControllerAxisInput;
zend_class_entry *appkit_ce_GCControllerDirectionPad;

static PHP_GINIT_FUNCTION(appkit)
{
#if defined(COMPILE_DL_APPKIT) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&appkit_globals->boxes, 32, NULL, NULL, 1);
	appkit_globals->callouts = NULL;
}

static PHP_GSHUTDOWN_FUNCTION(appkit)
{
	zend_hash_destroy(&appkit_globals->boxes);
}

PHP_MINIT_FUNCTION(appkit)
{
	register_appkit_symbols(module_number);
#ifdef APPKIT_PROBES
	/* Only a probe build has it: tests/Probes skips without it. */
	REGISTER_BOOL_CONSTANT("APPKIT_PROBES", true, CONST_PERSISTENT);
#endif
	appkit_ce_AppKitException = register_class_AppKitException(spl_ce_RuntimeException);

	appkit_register_NSObject();
	appkit_register_CALayer(module_number);
	appkit_register_NSResponder();
	appkit_register_NSApplication();
	appkit_register_NSEvent(module_number);
	appkit_register_NSDate();
	appkit_register_NSTimer();
	appkit_register_NSAnimationContext();
	appkit_register_NSError();
	appkit_register_NSPoint();
	appkit_register_NSGeometry();
	appkit_register_NSView(module_number);
	appkit_register_NSOpenGL(module_number);
	appkit_register_NSLayout();
	appkit_register_NSColor();
	appkit_register_NSFont(module_number);
	appkit_register_NSStackView();
	appkit_register_NSGridView();
	appkit_register_NSControls(module_number);
	appkit_register_NSCursor();
	appkit_register_NSGestureRecognizer();
	appkit_register_CAMediaTimingFunction(module_number);
	appkit_register_CAAnimation(module_number);
	appkit_register_NSSplitView(module_number);
	appkit_register_NSTableView();
	appkit_register_NSCollectionView(module_number);
	appkit_register_NSArray();
	appkit_register_NSToolbar(module_number);
	appkit_register_NSNotificationCenter(module_number);
	appkit_register_GameController(module_number);
	appkit_register_WebKit();
	appkit_register_NSWindow(module_number);
	appkit_register_NSPanel(module_number);
	appkit_register_NSPasteboard(module_number);
	appkit_register_NSDragging();
	appkit_register_NSAppearance(module_number);
	appkit_register_UTType();
	appkit_register_NSScreen();
	appkit_register_NSGraphicsContext();
	appkit_register_CADisplayLink();
	appkit_register_NSRunLoop();
	appkit_register_NSProcessInfo();
	appkit_register_NSLocale();
	appkit_register_NSDateFormatter();
	appkit_register_IOPMLib(module_number);
	appkit_register_NSMenu();
	appkit_register_ObjCGlue();

	appkit_register_CFType();
	appkit_register_CFRunLoop(module_number);
	appkit_register_CFFileDescriptor();
	appkit_register_CoreGraphics(module_number);
	appkit_register_CGDirectDisplay(module_number);
	appkit_register_CGEvent(module_number);
	appkit_register_IOSurface(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(appkit)
{
#if defined(COMPILE_DL_APPKIT) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_RSHUTDOWN_FUNCTION(appkit)
{
	appkit_callouts_detach_all();
	return SUCCESS;
}

PHP_MINFO_FUNCTION(appkit)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "appkit support", "enabled");
	php_info_print_table_row(2, "Version", PHP_APPKIT_VERSION);
	php_info_print_table_row(2, "macOS", [[[NSProcessInfo processInfo] operatingSystemVersionString] UTF8String]);
	php_info_print_table_end();
}

zend_module_entry appkit_module_entry = {
	STANDARD_MODULE_HEADER,
	"appkit",
	NULL,
	PHP_MINIT(appkit),
	NULL,
	PHP_RINIT(appkit),
	PHP_RSHUTDOWN(appkit),
	PHP_MINFO(appkit),
	PHP_APPKIT_VERSION,
	PHP_MODULE_GLOBALS(appkit),
	PHP_GINIT(appkit),
	PHP_GSHUTDOWN(appkit),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_APPKIT
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(appkit)
#endif
