/*
 * The glue every binding shares: one PHP object per native object, retained
 * while PHP holds it; NSExceptions turned into AppKitException; PHP callables
 * that native code calls back into.
 */

#ifndef APPKIT_RUNTIME_H
#define APPKIT_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "zend_enum.h"
#include "zend_exceptions.h"
#include "php_appkit.h"

#import <Foundation/Foundation.h>
#import <CoreFoundation/CoreFoundation.h>
#import <AppKit/AppKit.h>
#include <pthread.h>

/* A PHP callable held for native code to call back into. */
typedef struct appkit_callout {
	zval callable;                 /* UNDEF once detached at request end */
	uint32_t refcount;             /* native references to this record */
	CFTypeRef owner;               /* the native object calling back, not retained */
	void (*detach)(CFTypeRef);     /* stops owner from calling back */
	pthread_t thread;              /* the PHP thread that made it: the only thread that may enter its callable */
	struct appkit_callout *prev;
	struct appkit_callout *next;
} appkit_callout;

ZEND_BEGIN_MODULE_GLOBALS(appkit)
	HashTable boxes;               /* native address => zend_object*, not refcounted */
	appkit_callout *callouts;      /* every callout still attached this request */
ZEND_END_MODULE_GLOBALS(appkit)

ZEND_EXTERN_MODULE_GLOBALS(appkit)
#define APPKIT_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(appkit, v)

typedef struct {
	void *ptr;                     /* retained id or CFTypeRef, NULL before boxing */
	bool cf;                       /* CFRelease() on free instead of -release */
	zend_object std;
} appkit_object;

static zend_always_inline appkit_object *appkit_object_from(zend_object *obj)
{
	return (appkit_object *) ((char *) obj - offsetof(appkit_object, std));
}

#define APPKIT_ID(zobj) ((id) appkit_object_from(zobj)->ptr)
#define APPKIT_CF(zobj) ((CFTypeRef) appkit_object_from(zobj)->ptr)

extern zend_class_entry *appkit_ce_AppKitException;
extern zend_class_entry *appkit_ce_NSObject;
extern zend_class_entry *appkit_ce_NSResponder;
extern zend_class_entry *appkit_ce_NSApplication;
extern zend_class_entry *appkit_ce_NSApplicationActivationPolicy;
extern zend_class_entry *appkit_ce_NSApplicationTerminateReply;
extern zend_class_entry *appkit_ce_NSRequestUserAttentionType;
extern zend_class_entry *appkit_ce_NSEvent;
extern zend_class_entry *appkit_ce_NSEventType;
extern zend_class_entry *appkit_ce_NSEventMask;
extern zend_class_entry *appkit_ce_NSEventModifierFlags;
extern zend_class_entry *appkit_ce_NSDate;
extern zend_class_entry *appkit_ce_NSTimer;
extern zend_class_entry *appkit_ce_NSAnimationContext;
extern zend_class_entry *appkit_ce_NSError;
extern zend_class_entry *appkit_ce_NSPoint;
extern zend_class_entry *appkit_ce_CFType;
extern zend_class_entry *appkit_ce_CFAllocator;
extern zend_class_entry *appkit_ce_CFRunLoop;
extern zend_class_entry *appkit_ce_CFRunLoopRunResult;
extern zend_class_entry *appkit_ce_CFRunLoopSource;
extern zend_class_entry *appkit_ce_CFRunLoopObserver;
extern zend_class_entry *appkit_ce_CFFileDescriptor;
extern zend_class_entry *appkit_ce_CFData;
extern zend_class_entry *appkit_ce_CFRange;
extern zend_class_entry *appkit_ce_CGDataProvider;
extern zend_class_entry *appkit_ce_CGColorSpace;
extern zend_class_entry *appkit_ce_CGColor;
extern zend_class_entry *appkit_ce_CGImage;
extern zend_class_entry *appkit_ce_NSSize;
extern zend_class_entry *appkit_ce_NSRect;
extern zend_class_entry *appkit_ce_CALayer;
extern zend_class_entry *appkit_ce_CACornerMask;
extern zend_class_entry *appkit_ce_CAAutoresizingMask;
extern zend_class_entry *appkit_ce_CATransaction;
extern zend_class_entry *appkit_ce_NSView;
extern zend_class_entry *appkit_ce_NSWindow;
extern zend_class_entry *appkit_ce_NSWindowStyleMask;
extern zend_class_entry *appkit_ce_NSBackingStoreType;
extern zend_class_entry *appkit_ce_NSMenu;
extern zend_class_entry *appkit_ce_NSMenuItem;
extern zend_class_entry *appkit_ce_NSControlStateValue;
extern zend_class_entry *appkit_ce_ObjCDelegate;
extern zend_class_entry *appkit_ce_ObjCTarget;
extern zend_class_entry *appkit_ce_ObjCObserver;
extern zend_class_entry *appkit_ce_ObjCOpenGLView;
extern zend_class_entry *appkit_ce_NSOpenGLPixelFormat;
extern zend_class_entry *appkit_ce_NSOpenGLContext;
extern zend_class_entry *appkit_ce_NSOpenGLView;
extern zend_class_entry *appkit_ce_NSNotification;
extern zend_class_entry *appkit_ce_NSNotificationCenter;
extern zend_class_entry *appkit_ce_NSOperationQueue;
extern zend_class_entry *appkit_ce_NSCell;
extern zend_class_entry *appkit_ce_NSURL;
extern zend_class_entry *appkit_ce_NSFileManager;
extern zend_class_entry *appkit_ce_NSURLRequest;
extern zend_class_entry *appkit_ce_WKNavigation;
extern zend_class_entry *appkit_ce_WKWebViewConfiguration;
extern zend_class_entry *appkit_ce_WKWebView;
extern zend_class_entry *appkit_ce_WKUserScriptInjectionTime;
extern zend_class_entry *appkit_ce_WKUserScript;
extern zend_class_entry *appkit_ce_WKUserContentController;
extern zend_class_entry *appkit_ce_WKScriptMessage;
extern zend_class_entry *appkit_ce_NSEdgeInsets;
extern zend_class_entry *appkit_ce_NSLayoutAnchor;
extern zend_class_entry *appkit_ce_NSLayoutDimension;
extern zend_class_entry *appkit_ce_NSLayoutXAxisAnchor;
extern zend_class_entry *appkit_ce_NSLayoutYAxisAnchor;
extern zend_class_entry *appkit_ce_NSLayoutConstraint;
extern zend_class_entry *appkit_ce_NSColor;
extern zend_class_entry *appkit_ce_NSColorSpace;
extern zend_class_entry *appkit_ce_NSFont;
extern zend_class_entry *appkit_ce_NSFontManager;
extern zend_class_entry *appkit_ce_NSUserInterfaceLayoutOrientation;
extern zend_class_entry *appkit_ce_NSLayoutConstraintOrientation;
extern zend_class_entry *appkit_ce_NSStackViewGravity;
extern zend_class_entry *appkit_ce_NSLayoutAttribute;
extern zend_class_entry *appkit_ce_NSStackViewDistribution;
extern zend_class_entry *appkit_ce_NSStackView;
extern zend_class_entry *appkit_ce_NSGridCellPlacement;
extern zend_class_entry *appkit_ce_NSRange;
extern zend_class_entry *appkit_ce_NSGridView;
extern zend_class_entry *appkit_ce_NSGridCell;
extern zend_class_entry *appkit_ce_NSGridRow;
extern zend_class_entry *appkit_ce_NSGridColumn;
extern zend_class_entry *appkit_ce_NSTextAlignment;
extern zend_class_entry *appkit_ce_NSLineBreakMode;
extern zend_class_entry *appkit_ce_NSControl;
extern zend_class_entry *appkit_ce_NSTextField;
extern zend_class_entry *appkit_ce_NSSecureTextField;
extern zend_class_entry *appkit_ce_NSSearchField;
extern zend_class_entry *appkit_ce_NSButtonType;
extern zend_class_entry *appkit_ce_NSButton;
extern zend_class_entry *appkit_ce_NSSwitch;
extern zend_class_entry *appkit_ce_NSSegmentedControl;
extern zend_class_entry *appkit_ce_NSIndexPath;
extern zend_class_entry *appkit_ce_NSArray;
extern zend_class_entry *appkit_ce_NSMutableArray;
extern zend_class_entry *appkit_ce_NSToolbar;
extern zend_class_entry *appkit_ce_NSToolbarItem;
extern zend_class_entry *appkit_ce_NSMenuToolbarItem;
extern zend_class_entry *appkit_ce_NSToolbarDisplayMode;
extern zend_class_entry *appkit_ce_NSWindowToolbarStyle;
extern zend_class_entry *appkit_ce_NSCollectionViewLayout;
extern zend_class_entry *appkit_ce_NSCollectionViewFlowLayout;
extern zend_class_entry *appkit_ce_NSCollectionViewItem;
extern zend_class_entry *appkit_ce_NSCollectionView;
extern zend_class_entry *appkit_ce_NSSegmentSwitchTracking;
extern zend_class_entry *appkit_ce_NSSegmentStyle;
extern zend_class_entry *appkit_ce_NSSegmentDistribution;
extern zend_class_entry *appkit_ce_NSSlider;
extern zend_class_entry *appkit_ce_NSPopUpButton;
extern zend_class_entry *appkit_ce_NSCellImagePosition;
extern zend_class_entry *appkit_ce_NSBezelStyle;
extern zend_class_entry *appkit_ce_NSComboBox;
extern zend_class_entry *appkit_ce_NSControlSize;
extern zend_class_entry *appkit_ce_NSScrollerStyle;
extern zend_class_entry *appkit_ce_NSScrollerPart;
extern zend_class_entry *appkit_ce_NSScroller;
extern zend_class_entry *appkit_ce_NSTrackingAreaOptions;
extern zend_class_entry *appkit_ce_NSTrackingArea;
extern zend_class_entry *appkit_ce_NSEventPhase;
extern zend_class_entry *appkit_ce_NSWindowOrderingMode;
extern zend_class_entry *appkit_ce_NSDatePickerStyle;
extern zend_class_entry *appkit_ce_NSDatePickerMode;
extern zend_class_entry *appkit_ce_NSTimeZone;
extern zend_class_entry *appkit_ce_NSDatePicker;
extern zend_class_entry *appkit_ce_NSProgressIndicatorStyle;
extern zend_class_entry *appkit_ce_NSProgressIndicator;
extern zend_class_entry *appkit_ce_NSImage;
extern zend_class_entry *appkit_ce_NSImageRep;
extern zend_class_entry *appkit_ce_NSBitmapImageRep;
extern zend_class_entry *appkit_ce_NSAttributedString;
extern zend_class_entry *appkit_ce_NSParagraphStyle;
extern zend_class_entry *appkit_ce_NSMutableParagraphStyle;
extern zend_class_entry *appkit_ce_NSWorkspace;
extern zend_class_entry *appkit_ce_NSPanel;
extern zend_class_entry *appkit_ce_NSAlert;
extern zend_class_entry *appkit_ce_NSSavePanel;
extern zend_class_entry *appkit_ce_NSOpenPanel;
extern zend_class_entry *appkit_ce_NSPasteboard;
extern zend_class_entry *appkit_ce_NSDragOperation;
extern zend_class_entry *appkit_ce_NSDraggingInfo;
extern zend_class_entry *appkit_ce_NSAppearance;
extern zend_class_entry *appkit_ce_NSAlertStyle;
extern zend_class_entry *appkit_ce_UTType;
extern zend_class_entry *appkit_ce_NSImageScaling;
extern zend_class_entry *appkit_ce_NSImageView;
extern zend_class_entry *appkit_ce_NSBoxType;
extern zend_class_entry *appkit_ce_NSBox;
extern zend_class_entry *appkit_ce_NSScrollView;
extern zend_class_entry *appkit_ce_NSSplitViewDividerStyle;
extern zend_class_entry *appkit_ce_NSTabPosition;
extern zend_class_entry *appkit_ce_NSTabViewBorderType;
extern zend_class_entry *appkit_ce_NSSplitView;
extern zend_class_entry *appkit_ce_NSTabView;
extern zend_class_entry *appkit_ce_NSTabViewItem;
extern zend_class_entry *appkit_ce_NSTextView;
extern zend_class_entry *appkit_ce_NSMutableAttributedString;
extern zend_class_entry *appkit_ce_NSTextStorage;
extern zend_class_entry *appkit_ce_NSTextBlock;
extern zend_class_entry *appkit_ce_NSTextBlockValueType;
extern zend_class_entry *appkit_ce_NSTextBlockDimension;
extern zend_class_entry *appkit_ce_NSClipView;
extern zend_class_entry *appkit_ce_NSTextContainer;
extern zend_class_entry *appkit_ce_NSLayoutManager;
extern zend_class_entry *appkit_ce_NSIndexSet;
extern zend_class_entry *appkit_ce_NSMutableIndexSet;
extern zend_class_entry *appkit_ce_NSTableColumn;
extern zend_class_entry *appkit_ce_NSTableHeaderView;
extern zend_class_entry *appkit_ce_NSTableCellView;
extern zend_class_entry *appkit_ce_NSTableView;
extern zend_class_entry *appkit_ce_NSOutlineView;
extern zend_class_entry *appkit_ce_NSString;
extern zend_class_entry *appkit_ce_NSNumber;
extern zend_class_entry *appkit_ce_NSWindowCollectionBehavior;
extern zend_class_entry *appkit_ce_NSWindowTitleVisibility;
extern zend_class_entry *appkit_ce_NSWindowOcclusionState;
extern zend_class_entry *appkit_ce_NSViewLayerContentsRedrawPolicy;
extern zend_class_entry *appkit_ce_NSFocusRingType;
extern zend_class_entry *appkit_ce_NSCursor;
extern zend_class_entry *appkit_ce_NSCursorFrameResizePosition;
extern zend_class_entry *appkit_ce_NSCursorFrameResizeDirections;
extern zend_class_entry *appkit_ce_NSGestureRecognizer;
extern zend_class_entry *appkit_ce_NSClickGestureRecognizer;
extern zend_class_entry *appkit_ce_NSGestureRecognizerState;
extern zend_class_entry *appkit_ce_CAMediaTimingFunction;
extern zend_class_entry *appkit_ce_CAAnimation;
extern zend_class_entry *appkit_ce_CAPropertyAnimation;
extern zend_class_entry *appkit_ce_CABasicAnimation;
extern zend_class_entry *appkit_ce_NSScreen;
extern zend_class_entry *appkit_ce_CGDisplayMode;
extern zend_class_entry *appkit_ce_CGDisplay;
extern zend_class_entry *appkit_ce_CGInterpolationQuality;
extern zend_class_entry *appkit_ce_CGBlendMode;
extern zend_class_entry *appkit_ce_CGLineCap;
extern zend_class_entry *appkit_ce_CGLineJoin;
extern zend_class_entry *appkit_ce_CGAffineTransform;
extern zend_class_entry *appkit_ce_CGPath;
extern zend_class_entry *appkit_ce_CGGradient;
extern zend_class_entry *appkit_ce_CGFont;
extern zend_class_entry *appkit_ce_CTFont;
extern zend_class_entry *appkit_ce_CTFontDescriptor;
extern zend_class_entry *appkit_ce_CTLine;
extern zend_class_entry *appkit_ce_CTFramesetter;
extern zend_class_entry *appkit_ce_CTFrame;
extern zend_class_entry *appkit_ce_CGTextDrawingMode;
extern zend_class_entry *appkit_ce_CGBitmapContext;
extern zend_class_entry *appkit_ce_IOSurface;
extern zend_class_entry *appkit_ce_CGContext;
extern zend_class_entry *appkit_ce_NSGraphicsContext;
extern zend_class_entry *appkit_ce_CAFrameRateRange;
extern zend_class_entry *appkit_ce_CADisplayLink;
extern zend_class_entry *appkit_ce_NSRunLoop;
extern zend_class_entry *appkit_ce_NSActivityOptions;
extern zend_class_entry *appkit_ce_NSProcessInfo;
extern zend_class_entry *appkit_ce_NSLocale;
extern zend_class_entry *appkit_ce_NSDateFormatter;
extern zend_class_entry *appkit_ce_IOPMAssertion;
extern zend_class_entry *appkit_ce_NSOpenGLContextParameter;
extern zend_class_entry *appkit_ce_ObjCDrawView;
extern zend_class_entry *appkit_ce_ObjCStageWindow;
extern zend_class_entry *appkit_ce_ObjCClipView;
extern zend_class_entry *appkit_ce_ObjCKeyWindow;
extern zend_class_entry *appkit_ce_ObjCFocusView;
extern zend_class_entry *appkit_ce_CGEventType;
extern zend_class_entry *appkit_ce_CGMouseButton;
extern zend_class_entry *appkit_ce_CGScrollEventUnit;
extern zend_class_entry *appkit_ce_CGEvent;
extern zend_class_entry *appkit_ce_CGEventSourceStateID;
extern zend_class_entry *appkit_ce_CGEventSource;
extern zend_class_entry *appkit_ce_GCControllerPlayerIndex;
extern zend_class_entry *appkit_ce_GCController;
extern zend_class_entry *appkit_ce_GCPhysicalInputProfile;
extern zend_class_entry *appkit_ce_GCExtendedGamepad;
extern zend_class_entry *appkit_ce_GCMicroGamepad;
extern zend_class_entry *appkit_ce_GCControllerElement;
extern zend_class_entry *appkit_ce_GCControllerButtonInput;
extern zend_class_entry *appkit_ce_GCControllerAxisInput;
extern zend_class_entry *appkit_ce_GCControllerDirectionPad;

/* Class registration, one per stub, called from MINIT in hierarchy order. */
void appkit_register_NSObject(void);
void appkit_register_CALayer(int module_number);
void appkit_register_NSResponder(void);
void appkit_register_NSApplication(void);
void appkit_register_NSEvent(int module_number);
void appkit_register_NSDate(void);
void appkit_register_NSTimer(void);
void appkit_register_NSAnimationContext(void);
void appkit_register_NSError(void);
void appkit_register_NSPoint(void);
void appkit_register_CFType(void);
void appkit_register_CFRunLoop(int module_number);
void appkit_register_CFFileDescriptor(void);
void appkit_register_CoreGraphics(int module_number);
void appkit_register_NSGeometry(void);
void appkit_register_NSView(int module_number);
void appkit_register_NSWindow(int module_number);
void appkit_register_NSPanel(int module_number);
void appkit_register_NSPasteboard(int module_number);
void appkit_register_NSDragging(void);
void appkit_register_NSAppearance(int module_number);
void appkit_register_UTType(void);
void appkit_register_NSScreen(void);
void appkit_register_NSGraphicsContext(void);
void appkit_register_CADisplayLink(void);
void appkit_register_NSRunLoop(void);
void appkit_register_NSProcessInfo(void);
void appkit_register_NSLocale(void);
void appkit_register_NSDateFormatter(void);
void appkit_register_IOPMLib(int module_number);
void appkit_register_CGDirectDisplay(int module_number);
void appkit_register_CGEvent(int module_number);
void appkit_register_GameController(int module_number);
void appkit_register_NSMenu(void);
void appkit_register_ObjCGlue(void);
void appkit_register_NSOpenGL(int module_number);
void appkit_register_NSLayout(void);
void appkit_register_NSColor(void);
void appkit_register_NSFont(int module_number);
void appkit_register_NSStackView(void);
void appkit_register_NSGridView(void);
void appkit_register_NSControls(int module_number);
void appkit_register_NSSplitView(int module_number);
void appkit_register_NSTableView(void);
void appkit_register_NSCollectionView(int module_number);
void appkit_register_NSArray(void);
void appkit_register_NSToolbar(int module_number);
void appkit_register_NSNotificationCenter(int module_number);
void appkit_register_WebKit(void);
void appkit_register_IOSurface(int module_number);
void appkit_register_NSCursor(void);
void appkit_register_NSGestureRecognizer(void);
void appkit_register_CAMediaTimingFunction(int module_number);
void appkit_register_CAAnimation(int module_number);

/* Object model. */
void appkit_object_setup(zend_class_entry *ce);
void appkit_map_objc_class(const char *objc_class, zend_class_entry *ce);
void appkit_box_objc(zval *rv, id obj);
void appkit_box_cf(zval *rv, CFTypeRef ref);
void appkit_box_cf_as(zval *rv, CFTypeRef ref, zend_class_entry *ce);
void appkit_adopt_objc(zend_object *wrapper, id retained);
Class appkit_called_class(zend_execute_data *execute_data);

/* Values. */
NSString *appkit_nsstring(zend_string *str);
CFStringRef appkit_run_loop_mode(zend_string *mode);
zend_string *appkit_zend_string(CFStringRef str);
const char *appkit_cfstring_constant(CFStringRef str);
zend_long appkit_enum_value(zend_object *obj_or_null, zend_long fallback);
void appkit_return_enum(zval *rv, zend_class_entry *ce, zend_long value, bool int_fallback);
bool appkit_rect_from(zend_object *rect, uint32_t arg_num, NSRect *out);
bool appkit_size_from(zend_object *size, uint32_t arg_num, NSSize *out);
bool appkit_point_from(zend_object *point, uint32_t arg_num, NSPoint *out);
bool appkit_range_from(zend_object *range, uint32_t arg_num, NSRange *out);
bool appkit_edge_insets_from(zend_object *insets, uint32_t arg_num, NSEdgeInsets *out);
void appkit_return_edge_insets(zval *rv, NSEdgeInsets insets);
NSArray *appkit_view_array(HashTable *ht, uint32_t arg_num, id null_placeholder);
NSArray *appkit_object_array(HashTable *ht, zend_class_entry *ce, uint32_t arg_num);
void appkit_return_rect(zval *rv, NSRect rect);
void appkit_return_size(zval *rv, NSSize size);
void appkit_return_point(zval *rv, NSPoint point);
void appkit_return_range(zval *rv, NSRange range);
NSDictionary *appkit_nsdictionary(HashTable *ht, uint32_t arg_num);
bool appkit_attribute_value_fits(NSString *name, id value, uint32_t arg_num, const char *given);
void appkit_zval_from_id(zval *out, id value);

/* Errors. */
void appkit_throw_nsexception(NSException *e);
bool appkit_on_main_thread(void);

/* Callouts. */
appkit_callout *appkit_callout_new(zval *callable, void (*detach)(CFTypeRef));
const void *appkit_callout_retain(const void *info);
void appkit_callout_release(const void *info);
bool appkit_callout_can_enter(appkit_callout *callout);
void appkit_callout_invoke(appkit_callout *callout, uint32_t argc, zval *argv);
bool appkit_callout_call(appkit_callout *callout, uint32_t argc, zval *argv, zval *retval);
void appkit_callouts_detach_all(void);

/*
 * The probe switch. A kept refusal site reads `if (!APPKIT_PROBE_OFF("<id>") && (<check>))`.
 * A build configured with --enable-appkit-probes lets env APPKIT_PROBE_OFF=<id> turn that one
 * site off, so tests/Probes can show the crash the site prevents; any other build compiles
 * the switch out.
 */
#ifdef APPKIT_PROBES
bool appkit_probe_off(const char *id);
# define APPKIT_PROBE_OFF(id) appkit_probe_off(id)
#else
# define APPKIT_PROBE_OFF(id) 0
#endif

/*
 * Every binding body runs inside an autorelease pool and turns an NSException
 * into AppKitException. RETURN_* inside the body is fine: the pool drains on
 * the way out and anything returned was boxed (retained) first.
 */
#define APPKIT_BEGIN @autoreleasepool { @try {
#define APPKIT_END } @catch (NSException *appkit_exception) { appkit_throw_nsexception(appkit_exception); RETURN_THROWS(); } }

/*
 * The main-thread gate, only on the AppKit UI families (NSApplication, NSWindow, NSView and its
 * subclasses, NSMenu and NSMenuItem, NSScreen, NSEvent monitors, NSLayoutAnchor, CADisplayLink):
 * off the main thread AppKit traps the process there. Every other class runs on the thread it is
 * called from.
 */
#define APPKIT_REQUIRE_MAIN_THREAD() do { \
	if (!APPKIT_PROBE_OFF("main-thread-appkit-ui") && (!appkit_on_main_thread())) { \
		zend_throw_exception_ex(appkit_ce_AppKitException, 0, /* binding:main-thread-appkit-ui */ \
			"%s::%s() must be called on the main thread", \
			ZSTR_VAL(EX(func)->common.scope->name), ZSTR_VAL(EX(func)->common.function_name)); \
		RETURN_THROWS(); \
	} \
} while (0)

/* Owns the callout a notification block calls, so the block's lifetime is the callout's. */
@interface PHPAppKitBlockCallout : NSObject {
@public
	appkit_callout *callout;
}
@end

#endif
