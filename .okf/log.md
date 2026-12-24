# Log

## 2026-12-23

* **A flipped clip view**: glue class `ObjCClipView` (`on('isFlipped', fn (): bool)`, `off()`), an `NSClipView` whose `isFlipped` asks PHP ([glue](/architecture/glue.md)), and `NSScrollView::setContentView()`, 1:1 with a main-thread site. A scroll view given a flipped clip view keeps a document shorter than what is seen at its top, where AppKit's own clip view holds it at the bottom. Version stays 0.12.2.

* **Run loop observers, and a timer's fire date**: `CFRunLoopObserver` (`create(?CFAllocator, int activities, bool repeats, int order, callable)`, `getActivities()`, `doesRepeat()`, `getOrder()`, `invalidate()`, `isValid()`), `CFRunLoop::addObserver()`, `removeObserver()` and `containsObserver()`, and the `kCFRunLoop{Entry, BeforeTimers, BeforeSources, BeforeWaiting, AfterWaiting, Exit, AllActivities}` activities, each 1:1 in `src/CFRunLoop.m` ([surface](/api/surface.md)). `create` is [glue](/architecture/glue.md), as `CFFileDescriptor::create`: the callout gets `(CFRunLoopObserver, int activity)`, and the context is the extension's own. An observer is called only in the modes it was added to, and a run loop leaves a mode that holds no source or timer without running, so it calls no observer there. An observer added in `NSEventTrackingRunLoopMode` at `kCFRunLoopBeforeWaiting` is called each time AppKit, tracking the mouse, has handled what it had. `NSTimer::fireDate()` and `setFireDate()` move a timer that is already on a run loop. Tests: CFRunLoopTest (an observer's own values, called at entry and exit in its mode and not in another, one that does not repeat called once and then invalid, the activities' values, a callout that is not callable) and NSTimerTest (a timer due in an hour moved to 0.05 seconds and fired), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SupportTest and ConstantsTest. Still 0.12.2.

* **Explicit layer animation**: `CAAnimation` (`animation()`, `duration`, `beginTime`, `timingFunction`, `fillMode`, `isRemovedOnCompletion`, each with its setter, and the `kCAFillMode*` constants), `CAPropertyAnimation` (`animationWithKeyPath()`, `keyPath`, `isAdditive`, with setters) and `CABasicAnimation` (`fromValue`, `toValue`, `byValue`, with setters), each 1:1 in `src/CAAnimation.m` ([surface](/api/surface.md)). On `CALayer`: `setOpacity()`, `addAnimationForKey()`, `removeAnimationForKey()`, `removeAllAnimations()`, `animationForKey()` and `animationKeys()`. `NSNumber::numberWithDouble()` and `doubleValue()` make the number a basic animation runs between. None carries the main-thread gate, as `CALayer`. A basic animation has its own starting value, so it animates a layer that has not been drawn yet; a layer runs a copy of the animation it is given. Test: AnimationTest (Core Animation's defaults, each value set and read back, a copy run under a key and removed), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SurfaceTest, SupportTest, LayerTest and FontTest. Still 0.12.2.

* **The system's catalog colours**: 50 more of `NSColor`'s class colours, each 1:1 with no main-thread gate, as `controlAccentColor()` ([surface](/api/surface.md)): the label colours (`labelColor()` to `quinaryLabelColor()`), the text colours, `windowBackgroundColor()`, `underPageBackgroundColor()`, the control colours, the selection colours, `keyboardFocusIndicatorColor()`, the system fills (macOS 14) and the `system<Hue>Color()` set. Each follows the appearance, the accent and the contrast setting, and has components only once converted with `colorUsingColorSpace()`; `scrubberTexturedBackgroundColor()` is a pattern and converts to null. The plain colours (`blackColor`, `redColor`, …) are not bound. Test: ControlsTest (each describes itself by its name; the pattern colour answers null for sRGB), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SurfaceTest and SupportTest; SUPPORT.md regenerated, 933 / 7210. Still 0.12.2.

* **A cell's action on end of editing**: `NSCell::sendsActionOnEndEditing()` and `setSendsActionOnEndEditing()`, each 1:1 ([surface](/api/surface.md)), with no main-thread gate, as the other `NSCell` methods. A text field's cell answers true by AppKit's default: its control sends the action as editing ends by any means, a click elsewhere included. Test: ControlsTest (the default, set false and true and read back), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SurfaceTest, SupportTest and TableTest; SUPPORT.md regenerated, 883 / 7210. Still 0.12.2: no tag was published since.

* **0.12.2** `NSSearchField`'s own accessors, each 1:1 ([surface](/api/surface.md)): `searchTextBounds()`, `searchButtonBounds()`, `cancelButtonBounds()`, and `recentSearches()`, `recentsAutosaveName()`, `searchMenuTemplate()`, `sendsWholeSearchString()`, `maximumRecents()`, `sendsSearchStringImmediately()` with their setters. Each carries the main-thread gate at its own `main-thread-nssearchfield-*` site. `setRecentSearches()` takes a list and passes each entry as PHP converts it to a string. Test: ControlsTest (AppKit's defaults, each value set and read back, a menu template set and cleared; the search button, text and cancel button left to right inside the field), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SurfaceTest and SupportTest; SUPPORT.md regenerated, 881 / 7210. `PHP_APPKIT_VERSION` is 0.12.2.

## 2026-12-20

* **0.12.1** AppKit CI now runs on Sequoia and Tahoe. The font descriptor test compares the same face at two sizes, and the Display P3 test checks numeric components. The [gesture test](api/surface.md) checks the hit view and the delay setting before verifying the action recipient observed on each release.

* **Version**: 0.12.0 in `PHP_APPKIT_VERSION` (`php_appkit.h`); `branch-alias` `dev-main` is `0.12.x-dev`. Builds on PHP 8.6: `offsetof` in place of `XtOffsetOf`, which PHP 8.6 removed. CI builds and runs the suite on PHP 8.4, 8.5 and 8.6, NTS and ZTS; the suite moves to Pest 5, since Pest 4 does not install on PHP 8.6. A pushed `v*` tag asks the Homebrew tap to build and publish that version (`.github/workflows/brew.yml`). The tap's formula installs `appkit.so` alone, in its keg: no headers. The suite no longer assumes `install-macos.sh`: SurfaceTest reads what appkit registers from `ReflectionExtension`, GlueTest's zoomed frame lies inside the screen's visible frame (`zoom:` keeps it clear of the menu bar and Dock), ApiHeaderTest runs where `appkit.so` is in `extension_dir`. No API or behaviour change.

## 2026-12-17

* **A layer's geometry and Core Animation transactions**: `CALayer::removeFromSuperlayer()`, `bounds()`, `frame()`, `setFrame()`, `autoresizingMask()` and `setAutoresizingMask()` with the `CAAutoresizingMask` enum (`_Static_assert`-checked), and `CATransaction::begin()` and `commit()`, each 1:1 ([surface](/api/surface.md)). A `CAMetalLayer` joined to a view's backing layer this way follows the host's size through its autoresizing mask. Neither class carries the main-thread gate. Test: LayerTest (a Metal layer set to its host's bounds, width and height sizable, follows the host from 120 x 80 to 200 x 100 and leaves it again, each change inside a transaction), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SupportTest; SUPPORT.md regenerated, the eight listed under "Bound outside the measured library" as QuartzCore, 866 / 7210 unchanged. No version bump.

## 2026-12-14

* **Terminate reply**: the `NSApplicationTerminateReply` enum (`CANCEL`, `NOW`, `LATER`), `_Static_assert`-checked against the SDK ([surface](/api/surface.md)). An `ObjCDelegate` for `NSApplicationDelegate` answers `applicationShouldTerminate:` with its `->value`; the glue writes the integer as the reply. With no delegate, `terminate:` (Cmd+Q, the Dock's Quit) ends the process at once: PHP's shutdown functions do not run. Test: ConstantsTest (the three values), NSApplicationTest (a target-less menu item's `terminate:` asks the delegate once and the process carries on when it cancels), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with MenuTest and SurfaceTest. No version bump.

## 2026-12-13

* **Core Text frame size and drawing, and a font's own descriptor**: `CTFramesetter::suggestFrameSizeWithConstraints()`, `CTFrame::draw()`, `CTFont::copyFontDescriptor()` and `CGDataProvider::createWithURL()`, each 1:1 ([surface](/api/surface.md)). `suggestFrameSizeWithConstraints()` returns the `NSSize` and gives the range that fit back by reference as a `CFRange`; its string range goes through the same marshalling `createFrame()` uses. A variable font file's default face is reached as `CGDataProvider::createWithURL()` → `CGFont::createWithDataProvider()` → `CTFont::createWithGraphicsFont()` → `copyFontDescriptor()`: `CTFontManagerCreateFontDescriptorsFromURL()` lists such a file's named instances only (369 for `SFNS.ttf`, the first a compressed one). Test: CoreGraphicsTest (Helvetica 12 wraps into lines 15 apart inside a width of 100, the whole string fits, a height of 20 fits one line and part of the string, the drawn frame inks its lines; the system font's default face sets a line over twice as wide as its first named instance, and its copied descriptor sets the same line), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`.
* **Core Text frames**: `CTFramesetter` (`createWithAttributedString()`, `createFrame()`) and `CTFrame::getLineOrigins()`, each 1:1 ([surface](/api/surface.md)). `getLineOrigins()` answers one `NSPoint` per line in the range that exists and none past the last line, as Core Text writes them. A negative length is refused at site `ctframe-line-origins-negative-length` (outcome 2): Core Text reads it as a huge count and writes past the buffer, which `tests/Probes/LineOriginsTest.php` shows (SIGSEGV with the refusal off on a probe build). `bindings.json` typemaps `CGPoint` to `array`, for the origins list. Test: CoreGraphicsTest (Helvetica 12 sets two lines in a 400 x 100 box, the first baseline 12 below the top and the next 15 lower; a range past the last line answers none; a frame range past the string answers null), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with SupportTest; SUPPORT.md regenerated, 866 / 7210 unchanged. No version bump.
* **Core Text**: `CTFontManagerCreateFontDescriptorsFromURL()`, `CTFontDescriptor`, `CTFont::createWithFontDescriptor()`, `CTLine` (`createWithAttributedString()`, `getTypographicBounds()`, `getGlyphCount()`, `draw()`), `CGContext::setTextMatrix()`, `setTextPosition()` and `setTextDrawingMode()` with the `CGTextDrawingMode` enum (`_Static_assert`-checked), and the constant `kCTForegroundColorFromContextAttributeName`, each 1:1 ([surface](/api/surface.md)). An attributes array now takes a `CFType` value as well as an `NSObject` (a `CTFont` under `NSFontAttributeName`); the colour attributes still refuse anything but an `NSColor`, a `CGColor` included. `bindings.json` typemaps `CFURLRef` to `NSURL` and `CFAttributedStringRef` to `NSAttributedString`, and lists `appkit_affine_from` as marshalling. The ext-fb case left CoreGraphicsTest: ext-fb is not used here, and the address copy is covered by a `CFData`'s own bytes. Test: CoreGraphicsTest (a Helvetica.ttc face sets "Hello" as five glyphs, drawn only in the context's red, and in CLIP mode a blue fill lands only on the glyphs; a missing file answers null), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`, with FontTest, SupportTest and ControlsTest's attributed-string cases; SUPPORT.md regenerated, 866 / 7210 unchanged. No version bump.

## 2026-12-12

* **Image representations**: `NSImageRep::imageRepWithContentsOfFile()`, `pixelsWide()`, `pixelsHigh()` and `NSBitmapImageRep::CGImage()`, each 1:1, both classes mapped ([surface](/api/surface.md)). Test: ImageRepTest (a PNG read as an `NSBitmapImageRep` of 32 x 32 and its `CGImage`; a missing file answers null), passing on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`; SurfaceTest passes. No version bump.

## 2026-12-11

* **NSCollectionView**: `NSCollectionView::setSelectionIndexPaths(array $indexPaths)` bound 1:1 via `INDEX_PATHS_METHOD`, regenerated `stubs/NSCollectionView_arginfo.h`, built and installed for Homebrew PHP 8.4 NTS and ZTS via `install-macos.sh`. No version bump.

## 2026-12-02

* **Core Graphics and notifications**: `CGContext::setRGBFillColor()` and `fillRect()` (CGContextSetRGBFillColor, CGContextFillRect), `CGBitmapContext::getData()` (CGBitmapContextGetData), and the constants `NSWindowDidChangeBackingPropertiesNotification` and `NSWindowDidChangeScreenNotification`, each 1:1 ([surface](/api/surface.md)). Tests: CoreGraphicsTest (fill bytes read back, getData address) and ConstantsTest; 37 passed in the two files on Homebrew PHP 8.4 NTS and ZTS after `install-macos.sh`. No version bump.

## 2026-11-28

* **Version**: 0.11.3 in `PHP_APPKIT_VERSION` (`php_appkit.h`), the version test, the README and AGENTS; nothing else changed.

## 2026-11-27

* WebKit: `WKUserContentController` (init, userScripts, addUserScript:, removeAllUserScripts, addScriptMessageHandler:name:, removeScriptMessageHandlerForName:), `WKUserScript` and `WKUserScriptInjectionTime`, `WKScriptMessage` (body, webView, name), `WKWebViewConfiguration` userContentController / setUserContentController:, `WKWebView` loadFileURL:allowingReadAccessToURL: and evaluateJavaScript:completionHandler:, passed straight through; the two `WKWebView` calls keep the main-thread refusal (`main-thread-wkwebview-load-file-url-allowing-read-access-to-url`, `main-thread-wkwebview-evaluate-java-script-completion-handler`). A script message handler is an `ObjCDelegate('WKScriptMessageHandler')`. Measured: a JSON string and a number posted by a user script reach PHP as a string and a float; a script that throws gives the completion handler an `NSError`; a file page reads a script beside it. The first WebKit case now waits for the title too: WebKit can set it a run-loop pass after it reports the finish (it read empty once on ZTS). `tests/WebKitTest.php`; full suite 450 passed, 10 skipped, NTS and ZTS. [surface](api/surface.md)

## 2026-11-26

* `NSControl` cell and `NSCell` startTrackingAt:inView:, continueTracking:at:inView:, stopTracking:at:inView:mouseIsUp:, passed straight through. Measured: an NSSlider's cell moves the slider's value on each step (100 to 300 over a 200-point bar: 145.5, 190.9, 236.4, 281.8 for 40-point moves), a start on the bar away from the knob moves the value there, and none of the three sends the control's action; AppKit's own tracking loop does that. `tests/ControlsTest.php`. [surface](api/surface.md)

* `NSImage` setSize: and `NSFont` systemFontSize, passed straight through. Measured: an image file is drawn in a button at its own size whatever the button's font (a 72 px file at 72 dpi is 72 x 72 points), where an SF Symbol follows the font (the `heart` symbol is 16 x 14 at the 13-point system font, 19 x 16.5 at 15, 25.5 x 21 at 20); a one-pixel image set to 16 x 12 is drawn, and fitted by a borderless button, at 16 x 12. `tests/ControlsTest.php`, `tests/FontTest.php`.

* `NSAppearance` (`appearanceNamed:`, `name`), the constants `NSAppearanceNameAqua` and `NSAppearanceNameDarkAqua`, and `NSApplication` `appearance` / `setAppearance:` (null clears it), passed straight through; no main-thread gate (a refusal needs a `sites` entry and probe of its own). `tests/AppearanceTest.php`. [surface](api/surface.md)

* `NSButton` bezelStyle / setBezelStyle: and the `NSBezelStyle` enum (the SDK's current names; the deprecated aliases share their values and are left out; `AUTOMATIC` is not in the static assert, being macOS 14 API). Passed straight through, as imageHugsTitle. Measured: the help bezel makes the button's intrinsic size a square, other than the push button's. `tests/ControlsTest.php` (one case; 94 passed with `SurfaceTest`, NTS and ZTS). SUPPORT.md: 851 / 7210.

## 2026-11-25

* `NSButton` imageHugsTitle / setImageHugsTitle:, passed straight through (no main-thread gate: such a gate is a refusal and needs a `sites` entry and probe of its own). Measured: a borderless 108-wide button with a trailing symbol and a 76-wide intrinsic size lays its title at x 0..91 and image at 93..108 with the flag off, title 18..73 and image 75..90 with it on. `tests/ControlsTest.php`: the flag round-trips; in a window screenshot a trailing image is at the right edge off, and beside the centred title on. NTS and ZTS. [surface](api/surface.md)

* `NSLayoutDimension` constraintEqualToAnchor:multiplier: and constraintEqualToAnchor:multiplier:constant:, the anchor an `NSLayoutDimension` (another kind is a TypeError). No main-thread gate: such a gate is a refusal and needs a `sites` entry and probe of its own. Measured: height = width × 0.5 lays out 240 wide as 120 high in one `layoutSubtreeIfNeeded`, follows a new width (300 → 150), and with constant 10 gives 160. `tests/LayoutTest.php`. NTS and ZTS. [surface](api/surface.md)

* `NSGestureRecognizer` and `NSClickGestureRecognizer` (new stub and `src/NSGestureRecognizer.m`): initWithTarget:action: (static, the called class), isEnabled / setEnabled:, state (enum `NSGestureRecognizerState`, `_Static_assert`-checked; Recognized is Ended's alias and no case), delaysPrimaryMouseButtonEvents / setDelaysPrimaryMouseButtonEvents:, locationInView:, view; buttonMask / setButtonMask:, numberOfClicksRequired / setNumberOfClicksRequired:. `NSView` gestureRecognizers, addGestureRecognizer:, removeGestureRecognizer:. `NSAnimationContext` timingFunction / setTimingFunction:. `CAMediaTimingFunction` (new stub and `src/CAMediaTimingFunction.m`): +functionWithName: with the five `kCAMediaTimingFunction*` names, +functionWithControlPoints::::. No main-thread gate on any. Measured: a posted left click on a view fires its click recognizer's ObjCTarget with the recognizer, in state ENDED and with the click's location; afterwards it is POSSIBLE and its location 0,0. A new click recognizer delays the left press (YES; the header comment says NO), so a click on a button inside its view goes to the recognizer and not the button; with NO the button acts and the recognizer does not (the same in a Swift AppKit app). An unknown timing function name raises CAMediaTimingFunctionInvalid. `tests/GestureTest.php`, `tests/AnimationTest.php`, `tests/SurfaceTest.php`. NTS and ZTS. [surface](api/surface.md)

* `NSView` clipsToBounds / setClipsToBounds:. No main-thread gate: such a gate is a refusal and needs a `sites` entry and probe of its own. Measured: a layer-backed view's layer masksToBounds follows it both ways; AppKit turns it on for an NSView or NSStackView once its layer gets a corner radius (not for an NSTextField), over a masksToBounds set on the layer. `tests/ControlsTest.php`. NTS and ZTS. [surface](api/surface.md)

* `CALayer` maskedCorners / setMaskedCorners: with the NS_OPTIONS enum `CACornerMask` (CALayer.h; cases `MIN_X_MIN_Y_CORNER` 1, `MAX_X_MIN_Y_CORNER` 2, `MIN_X_MAX_Y_CORNER` 4, `MAX_X_MAX_Y_CORNER` 8, `_Static_assert`-checked); the getter answers `int`, the setter takes a case or OR'd ints, as `NSWindowStyleMask` does. Measured: a new layer answers 15, all four corners. `tests/LayerTest.php`: each corner and combinations round-trip; a layer-backed view's layer with cornerRadius 20, masksToBounds and the two MinY corners reads back 3. NTS and ZTS. [surface](api/surface.md)

## 2026-11-24

* `NSControl` controlSize / setControlSize: with the existing enum `NSControlSize`. No main-thread gate: such a gate is a refusal and needs a `sites` entry and probe of its own. Measured: a new NSSearchField is REGULAR, intrinsic height 22; LARGE makes it 30. `tests/ControlsTest.php`. NTS and ZTS. [surface](api/surface.md)

* `NSColor::separatorColor`, `gridColor` (catalog colours, as linkColor is); `NSScrollView` contentInsets / setContentInsets: (`NSEdgeInsets`, marshalled as NSStackView's edgeInsets) and automaticallyAdjustsContentInsets / setAutomaticallyAdjustsContentInsets: (YES on a new scroll view). No main-thread gate on the four scroll view methods: no `sites` entry of their own. `tests/ControlsTest.php`: a contentInsets round trip with adjusting off. NTS and ZTS. [surface](api/surface.md)

* `NSTextField` isBordered / setBordered:; `NSView` toolTip / setToolTip: (nullable) and focusRingType / setFocusRingType: with the enum `NSFocusRingType` (NSGraphics.h); `CALayer` borderWidth / setBorderWidth: and borderColor / setBorderColor: (`?CGColor`, bound as backgroundColor is); `NSColor::linkColor` (a catalog colour: `redComponent()` raises until converted); `NSImage::imageWithSystemSymbolNameAccessibilityDescription` (null for a name no SF Symbol has); `NSButton` attributedTitle / setAttributedTitle:; `NSSearchField`, an `NSTextField` made with the inherited `initWithFrame()`. `NSCursor` (new stub and `src/NSCursor.m`): the class cursors currentCursor, arrowCursor, IBeamCursor, pointingHandCursor, crosshairCursor, openHandCursor, closedHandCursor, operationNotAllowedCursor, resizeLeftRightCursor, resizeUpDownCursor (API_TO_BE_DEPRECATED in SDK 15.4), frameResizeCursorFromPosition:inDirections: (macOS 15) with the enums `NSCursorFrameResizePosition` (a corner is two edges ORed: the diagonal cursors) and `NSCursorFrameResizeDirections`, set, push, +pop; the instance -pop is not bound, since a PHP class has one `pop`. Enum values `_Static_assert`-checked. The new NSView, NSTextField and NSButton methods carry no main-thread gate: such a gate is a refusal and needs a `sites` entry and probe of its own. Measured: set then push then +pop leaves `currentCursor` the cursor that was set. `tests/CursorTest.php`, `tests/ControlsTest.php`, `tests/LayerTest.php`, `tests/SurfaceTest.php`. NTS and ZTS. [surface](api/surface.md)

## 2026-11-19

* `IOSurface::lockWithOptionsSeed`, `unlockWithOptionsSeed` (lockWithOptions:seed:, unlockWithOptions:seed:), on the maintainer's `kern_return_t` typemap entry. The seed is an address (0: none), as ext-guard reads a `uint32_t *`. Measured: a lock answers kIOReturnSuccess and writes the seed (1 on a new surface); an unlock without a lock answers kIOReturnBadArgument (-536870206); a read-only pair succeeds. `tests/IOSurfaceTest.php`; a build that drops the seed and answers 0 for every unlock fails it. NTS and ZTS.

* `IOSurface` (the Objective-C class; IOSurface.framework joins `APPKIT_FRAMEWORKS`): initWithProperties:, baseAddress, bytesPerRow, width, height, isInUse, setAttachment:forKey:, attachmentForKey:, the `IOSurfacePropertyKey*` names, `kIOSurfaceColorSpace`, `kIOSurfaceLock*`. Measured in a standalone program on a built-in XDR display (Color LCD): a 1280×840 BGRA frame shown as layer contents runs at 183 frames a second as an sRGB-tagged CGImage (Core Animation converts it on the CPU), 2,187 as a CGImage in the window's space (no conversion, colours wrong: sRGB red shows 255,0,0), and 5,296 as an IOSurface tagged sRGB, copy into it included, with colours right (sRGB red shows 234,51,35 on screen, as the CGImage path does). `lockWithOptions:seed:` and `unlockWithOptions:seed:` are not bound: ext-guard cannot resolve their `kern_return_t` return without a `typemap` entry, which is the maintainer's. `tests/IOSurfaceTest.php`; a build whose `width` answers the height and whose `attachmentForKey:` answers nil fails it. NTS and ZTS. [surface](api/surface.md)

* `CGBitmapContext::create` (CGBitmapContextCreate, its own class, a `CGContext`), `CGContext::setBlendMode` with the enum `CGBlendMode` (SDK values, `_Static_assert`-checked) and `CGColorSpace::copyICCData`. A bitmap context over an address is the native way to copy an image into memory a layer can take: under `CGBlendMode::COPY`, drawing an image of the same format replaces the bytes as they are, a transparent pixel over an opaque one included. `CGContext` is no longer final. `tests/CoreGraphicsTest.php`; a build whose `setBlendMode` does nothing fails it. NTS and ZTS. [surface](api/surface.md)

* `NSColorSpace::CGColorSpace` (the CGColorSpace property): the Core Graphics colour space an AppKit one is backed by, or null. With it a window's own colour space (`NSWindow::colorSpace()`) can tag a CGImage. Measured in topside-dev's demo on a built-in XDR display: a layer whose image is tagged sRGB spends 76% of the main thread in Core Animation's colour conversion (`CA::Render::copy_image`) on every commit, and a 640×420 canvas tops out at 207 frames a second; tagged with the window's own space the conversion is gone (3 samples of 3,234) and the same canvas reaches 693. `tests/WindowTest.php`: Display P3 and sRGB round-trip through it; a build that answers sRGB's space for every colour space fails it. NTS and ZTS. [surface](api/surface.md)

## 2026-11-14

* `CGEvent::create`, `getType`, `setType`, `getDoubleValueField`, `setDoubleValueField` (CGEventCreate, CGEventGetType, CGEventSetType, CGEventGet/SetDoubleValueField). `setType` and `getType` take and answer an int for a type no `CGEventType` case names, cast to Quartz's 32-bit type. With them PHP builds real trackpad gestures: type 29, IOHID kind in integer field 110 (8 zoom, 5 rotation, 32 force), magnification in double 113, degrees in double 114, force pressure in double 119, stage in integer 143, stage transition in double 113, IOHID phase in integer 132; `NSEvent::eventWithCGEvent` reads them as MAGNIFY, ROTATE and PRESSURE. Probed: fields 113 and 114 share one slot on a gesture event; on a magnify, `rotation()`, `pressure()`, `stage()` and `stageTransition()` raise, as `magnification()` and `stage()` do on a rotate and `magnification()` on a force click; pressure and stage transition are 32-bit floats. `tests/NSEventTest.php` (every phase, both rotation directions, stages 0 to 2, the wrong-kind raises) and `tests/CGEventTest.php`. NTS and ZTS. `GlueTest`'s window frame (y 75, not 60) fails on this screen at `cb26bf0` too.

* `NSEvent::magnification`, `rotation`, `pressure`, `stage`, `stageTransition`: the gesture and force-click accessors, each a hand-written method. Probed on a mouse event: `pressure()` answers the value it was built with, `rotation()` answers 0, and `magnification()`, `stage()` and `stageTransition()` raise `NSInternalInconsistencyException`, which surfaces as `AppKitException`. `tests/NSEventTest.php`. NTS and ZTS.

* `NSOpenGLContext::initWithCGLContextObj` (initWithCGLContextObj:) wraps a CGL context ext-opengl made, from the address `CGLContextObj::pointer()` gives; null when AppKit makes none. The address is trusted, as every pointer hand-off is. `tests/OpenGLTest.php`: the wrapper reports the same CGL context, and making it current makes that context current. NTS and ZTS. [surface](api/surface.md)

## 2026-11-13

* `CFData` gains `createMutable` (CFDataCreateMutable), `setLength` (CFDataSetLength), `getMutableBytePtr` (CFDataGetMutableBytePtr) and `getBytes` (CFDataGetBytes), and the value class `CFRange`. Together they are memory at an address that PHP can read back as a string: what a call that writes to an address (Metal's `getBytes:`) needs, with no other extension. `getBytes` fills a by-reference string; its `CFRange` is marshalled by `appkit_range_from`. No refusal was added (`sites` is the maintainer's). Measured, each in its own process: a range past the length aborts (Core Foundation's own assertion, exit 134); `setLength` past a fixed capacity traps (exit 133); `setLength(-1)` raises NSMallocException, translated to AppKitException. `tests/CoreGraphicsTest.php`, NTS and ZTS. [surface](api/surface.md)

## 2026-11-11

* 0.11.2: `CMTime`, `AVPlayerItem`, `AVPlayer`, `AVPlayerView`, their enums and `AVPlayerItemDidPlayToEndTimeNotification` are no longer bound here; `src/AVKit.m`, the AVKit stub, `tests/VideoTest.php` and its clip are gone, and AVKit, AVFoundation and CoreMedia are no longer linked. `NSURL` stays, now in `src/NSObject.m`. `SurfaceTest` checks a bare appkit has none of the AV classes.
* The installer and `PHP_INSTALL_HEADERS` put `php_appkit.h`, `php_appkit_api.h`, `src/runtime.h` and `src/controls.h` under `$(php-config --include-dir)/ext/appkit`, for an extension whose classes extend appkit's (`appkit_object_setup`, `appkit_map_objc_class`). `tests/ApiHeaderTest.php`.
* `appkit_box_cf_as(rv, ref, ce)`: boxes a CF object as a given `CFType` subclass, for CF types `appkit_box_cf`'s type table does not know (one PHP object per native object, retained as `appkit_box_cf` does).

## 2026-11-10

* WebKit (framework linked): `WKWebView` initWithFrame:configuration:, setNavigationDelegate:, loadRequest:, loadHTMLString:baseURL:, title, URL, isLoading, canGoBack/canGoForward, goBack/goForward, reload, stopLoading; `WKWebViewConfiguration` init; `NSURLRequest` requestWithURL:, URL; `WKNavigation`. Each WKWebView call keeps the main-thread refusal (`main-thread-wkwebview-*`, probe `tests/Probes/MainThreadTest.php`). `tests/WebKitTest.php` (2 passed, ZTS).

* `NSTableView::rowForView:`; `NSCollectionView` indexPathForItem:, selectionIndexPaths (the NSSet as an array), deselectItemsAtIndexPaths:. No refusal. Tests in `tests/TableRowsTest.php` and `tests/SegmentedAndCollectionTest.php` (12 passed, ZTS, no window).

* `NSTableView` rowHeight (+set), makeViewWithIdentifier:owner:, insertRowsAtIndexes:withAnimation:, removeRowsAtIndexes:withAnimation:, reloadDataForRowIndexes:columnIndexes:, noteNumberOfRowsChanged; `NSTableView::ANIMATION_*` (`NSTableViewAnimationOptions`, `@cvalue`). No refusal. A view-based table's cells come from an `ObjCDelegate('NSTableViewDelegate')` answering `tableView:viewForTableColumn:row:`. `tests/TableRowsTest.php` (3 passed, NTS, no window).
* Boxing: an `NSProxy` is mapped to its PHP class through `[obj class]` (the class it stands for), not its private runtime class. `NSView::animator()`: a collection view's animator is an `NSCollectionView`, and `deleteItemsAtIndexPaths:` through it inside an `NSAnimationContext` group animates.
* `NSCollectionViewItem` view / setView; `NSCollectionView` insert, delete, reload and scroll-to items (a PHP array of `NSIndexPath` as an `NSSet`, through the new marshal helper `appkit_object_array`), `NSCollectionViewScrollPosition*` constants. New source `src/NSArray.m`: `NSArray` count, objectAtIndex (an NSString as a string), `NSMutableArray` array, addObject (a string as an NSString). New source `src/NSToolbar.m`: `NSToolbar` (initWithIdentifier, delegate, display mode, visible, customization, insert and remove items, selected item identifier), `NSToolbarItem` (initWithItemIdentifier, label, view, bordered), enums `NSToolbarDisplayMode`, `NSWindowToolbarStyle`, constants `NSToolbarFlexibleSpaceItemIdentifier`, `NSToolbarSpaceItemIdentifier`. `NSWindow` toolbar, toolbarStyle (+set). `NSView` identifier (+set). A toolbar delegate returns its identifier lists as `NSMutableArray`; it gets item identifiers as `NSString`. No refusal. `tests/SegmentedAndCollectionTest.php` (6 passed, NTS). `GlueTest` "struct argument" fails here with and without this change (windowWillResize:toSize: not sent to an unshown window).
* `NSSegmentedControl` (segment count, selection, label, image, width and enabled per segment, tracking mode, style, distribution; enums `NSSegmentSwitchTracking`, `NSSegmentStyle`, `NSSegmentDistribution`, `_Static_assert`-checked). New source `src/NSCollectionView.m`: `NSIndexPath` (`indexPathForItem:inSection:`, item, section), `NSCollectionViewLayout` invalidateLayout, `NSCollectionViewFlowLayout` (init, item size, spacings, section inset), `NSCollectionViewItem` (init, isSelected, collectionView), `NSCollectionView` (layout, data source, delegate, reloadData, sections and items, selectable, multiple selection, registerClass:forItemWithIdentifier:, makeItemWithIdentifier:forIndexPath:, itemAtIndexPath:, indexPathForItemAtPoint:). No refusal. The data source is an `ObjCDelegate('NSCollectionViewDataSource')`. `tests/SegmentedAndCollectionTest.php` (3 passed, NTS). Not yet bound: `NSViewController` view / setView (the guard does not read `IBOutlet`), and the `NSSet<NSIndexPath>` calls (insert, delete, reload, scroll to items).

## 2026-11-09

* `CALayer` `cornerRadius` / `setCornerRadius:`, no refusal. `tests/AnimationTest.php` (5 passed, ZTS): a layer starts at radius 0 and keeps the radius it is given.

* `CALayer` `opacity` and `presentationLayer`, no refusal: the layer as Core Animation draws it now, mid-animation values included; null before the layer is committed.

* `NSAnimationContext` (+beginGrouping, +endGrouping, +currentContext, duration, allowsImplicitAnimation, each with its setter) and `NSView` `alphaValue` / `setAlphaValue:` / `setBoundsOrigin:`. No block API (runAnimationGroup:, completionHandler) is bound; a group is opened and closed by hand. They carry no main-thread refusal. `tests/AnimationTest.php` (3 passed, NTS): a group's context keeps its duration and implicit-animation flag, a view takes the alpha it is set to, and a bounds origin moves without moving the frame.

## 2026-11-08

* **Version**: 0.11.1 in `PHP_APPKIT_VERSION` (`php_appkit.h`) and the version test; nothing else changed.

* `NSTimer` (scheduledTimerWithTimeInterval:target:selector:userInfo:repeats:, invalidate, isValid) and `NSApplication` `stopModalWithCode:` and `modalWindow`. They carry no main-thread refusal: AppKit answers a call off the main thread. `tests/NSTimerTest.php` (3 passed on a scratch build, ZTS): a repeating timer fires into PHP through an `ObjCTarget` while the run loop runs and stops after `invalidate`, a one-shot fires once, and `modalWindow` is null outside a modal session. `tests/PartialRedrawTest.php` takes its pinned buffer from ext-posi (`posi_mem_alloc`), not FFI.

## 2026-11-07

* `NSColor` controlAccentColor (+[NSColor controlAccentColor], a catalog colour: `colorUsingColorSpace:` sRGB before reading components). No refusal site: the call returns a colour and raises nothing. 685 / 7210.

## 2026-11-04

* `NSFont` ascender, descender, leading and isFixedPitch; `NSFontManager` convertFont:toHaveTrait: and traitsOfFont:, with `NSItalicFontMask` and `NSBoldFontMask` (registered with the module's constants); `NSString` sizeWithAttributes:; `NSNumber` numberWithInteger: and integerValue (any thread); `NSUnderlineStyleAttributeName`, `NSStrikethroughStyleAttributeName` and `NSUnderlineStyle`; `NSParagraphStyle` defaultTabInterval and tabStops, `NSMutableParagraphStyle` setDefaultTabInterval: and setTabStops: (entries that are not NSTextTab are left out); `NSTextView` alignment and defaultParagraphStyle (+set), each with its own main-thread site. 684 / 7210.

## 2026-10-28

* **Version**: 0.11.0 in `PHP_APPKIT_VERSION` (`php_appkit.h`); `branch-alias` `dev-main` is `0.11.x-dev`. Promoted with the Venusian 0.11 ecosystem. No API or behaviour change. SurfaceTest expects `NSPopUpButton`'s parent `NSButton`, as the 2026-10-23 surface change declared. Built and loaded on Homebrew PHP 8.4 NTS and ZTS: 347 passed, 10 skipped on each.

## 2026-10-27

* `NSAlert` alertStyle (`NSAlertStyle`), showsSuppressionButton and suppressionButton (+set); `NSSavePanel` allowedContentTypes and showsHiddenFiles (+set), each with its own main-thread site; `UTType` typeWithFilenameExtension: and identifier (UniformTypeIdentifiers framework, any thread); `NSPasteboard` availableTypeFromArray: and changeCount. Array setters skip entries of the wrong type. 669 / 7210.

## 2026-10-26

* `NSResponder::interpretKeyEvents` (its own main-thread site); glue `ObjCFocusView` forwards `keyDown:`, `keyUp:`, `flagsChanged:`, `insertText:replacementRange:` and `doCommandBySelector:` to PHP handlers (false = NSView's own) and conforms to `NSTextInputClient`, holding a dead key's marked text itself. 658 / 7210. [glue](architecture/glue.md)
* Glue `ObjCFocusView` forwards the standard edit actions `cut:`, `copy:`, `paste:`, `selectAll:`, `undo:`, `redo:` with their sender (false = next responder), answering `respondsToSelector:` for each only while a handler is set. [glue](architecture/glue.md)

## 2026-10-24

* `NSScroller` `rectForPart:` (scroller coordinates) and `testPart:` (window coordinates, as an event's `locationInWindow`): a scroller that tracks its own knob drag, so the app's loop runs during it.

## 2026-10-23

* `NSComboBox` (object values as strings), `NSScroller` (style, knob proportion, hit part, width per style, the preferred-style notification), `NSTrackingArea`, `NSButton` image, image position (`NSCellImagePosition`) and bordered, `NSMenuItem` image, `NSControl` refusesFirstResponder, `NSView` convertRect:toView: and tracking areas, `NSEvent` phase / momentumPhase / trackingArea (`NSEventPhase`), `NSWindow` child windows (`NSWindowOrderingMode`) and convertRectToScreen:, `NSTabView` insertTabViewItem:atIndex:. `NSPopUpButton` extends `NSButton`, as the header declares. Each new UI method has its own main-thread site; NSEvent and NSTrackingArea readers have none. 655 / 7210. [surface](api/surface.md)

## 2026-10-22

* Key-view loop: `NSView` nextKeyView (+set); `NSWindow` initialFirstResponder (+set), selectNextKeyView:, selectPreviousKeyView:, setAutorecalculatesKeyViewLoop:; `NSResponder` acceptsFirstResponder; glue `ObjCFocusView` (acceptsFirstResponder handler) and `ObjCKeyWindow` (keyDown: handler; false = NSWindow's own). Each with its own main-thread site. [surface](api/surface.md), [glue](architecture/glue.md)
* Coverage: `scripts/support.php` writes `SUPPORT.md` (every live AppKit method and property accessor from clang's AST dump of the SDK headers, bound or not; protocol methods not counted; a stub method on a subclass counts for the ancestor's member) and the README API badge; `--check` compares without the date. 609 / 7210 on the macOS SDK.
* Fix: an enum read with an int fallback (`NSEvent::type()`, button and menu item `state`) crashed on a value no case has: Zend answers it with SUCCESS and no case. It now returns the int. An `NSOpenPanel` sheet posts the private event type 21. [surface](api/surface.md)

## 2026-10-21

* 0.10.3: `NSAlert`, `NSPanel`, `NSSavePanel`, `NSOpenPanel` (each UI method with its own main-thread site; both `beginSheetModalForWindowCompletionHandler` forward a `^(NSModalResponse)` block), `NSPasteboard` (any thread), `NSAlertFirstButtonReturn`, `NSModalResponseOK`, `NSModalResponseCancel`, `NSPasteboardTypeString`. [surface](api/surface.md)

## 2026-10-20

* 0.10.3: `NSWindow` sheets (`beginSheetCompletionHandler` forwards a `^(NSModalResponse)` block to the closure, `endSheet`, `endSheetReturnCode`, `sheets`, `attachedSheet`, `sheetParent`), `NSButton::keyEquivalent` / `setKeyEquivalent`, `NSView::isHiddenOrHasHiddenAncestor`; each with its own main-thread site. [surface](api/surface.md)
* 0.10.3: `NSMenu::performKeyEquivalent` (its own main-thread site), `CGEvent::createKeyboardEvent`, `getFlags`, `setFlags`, the arrow, F1-F12, Delete, Home, End, Page Up and Page Down function-key characters, `NSBackspaceCharacter`, `NSTabCharacter`. AppKit matches a key equivalent's Shift exactly only for a key event that carries its Quartz event (`eventWithCGEvent`); one made with `keyEventWithType…` matches Shift loosely. [surface](api/surface.md)

## 2026-10-18

* 0.10.3: `NSOutlineView` (outline column, expand/collapse, item ↔ row, reload, indentation), `NSTableView` double action, clicked row, `scrollRowToVisible:`, `NSString` (`stringWithString:`, `UTF8String`; every AppKit string boxes as it), `NSNotification::userInfo`, `NSCarriageReturnCharacter` / `NSEnterCharacter`. Each new UI method carries its own main-thread site. [surface](api/surface.md)

## 2026-10-16

* 1:1 remediation, 0.10.2. Names and types native: `CMTime::make` / `makeWithSeconds` / `getSeconds`, `CFType::copyDescription`, `NSRequestUserAttentionType::*_REQUEST`, `NSTextBlockValueType::*_VALUE_TYPE`, `glyphRangeForCharacterRangeActualCharacterRange`, `?CFAllocator` on CF creators, `?CGEventSource` on CGEvent creators, `?NSGraphicsContext` on NSEvent constructors, every struct field required. New 1:1 bindings: `CGColor`, `CFAllocator`, `CGEventSource::create`, `NSError`, `NSLayoutDimension` / `NSLayoutXAxisAnchor` / `NSLayoutYAxisAnchor` (the `…ToConstant` methods on the dimension), CALayer backgroundColor / contents / contentsGravity / masksToBounds, `NSColor` CGColor / colorWithCGColor: / colorUsingColorSpace:, `NSWindow` canBecomeKeyWindow / canBecomeMainWindow, `NSGridCell::emptyContentView`, `ObjCObserver::OPTION_PRIOR`, `kCGError*`, `kIOReturnSuccess`. Pass-through: CGError / IOReturn returned as `int` (out-parameters by reference), null from CF/CG creates, AppKit's clamps and exceptions, availability through the unrecognized-selector exception; the main-thread gate only on AppKit UI classes. Kept refusals only at eight probed crash sites, each `/* binding:<id> */` with a `tests/Probes` test and the `--enable-appkit-probes` build. Glue forwards only: `ObjCOpenGLView` hands `(view, dirty)` with no make-current/flush, `ObjCStageWindow` `on`/`off` handlers for both overrides, `ObjCObserver` native options + context + whole change dictionary, local monitor return passed to AppKit, delegate structs and `char` marshalled both ways, `createDirect` untagged. Invented API removed: NSView `layer*` helpers and `setLayer:` wantsLayer toggling, `NSAttributedString::attributeAtIndex`, NSColor sRGB conversion, NSGridView null ↔ empty cell, `ObjCStageWindow::canBecomeKey` / `setCanBecomeKey`, `CMTime::withSeconds` / `seconds`, `CFType::description`. AGENTS.md. [surface](api/surface.md), [glue](architecture/glue.md), [errors and threads](architecture/errors-and-threads.md)
* NSSplitView (divider style, positions, arranged subviews, holding priorities), NSTabView and NSTabViewItem, NSEvent local event monitors. 0.10.2. [surface](api/surface.md)

## 2026-10-14

* Text storage attributes (NSMutableAttributedString, NSTextStorage, foreground and background colour names), NSTextBlock and paragraph text blocks, NSClipView scrolling and bounds notifications, NSTextView selection, resizing and max size, NSTextContainer size and width tracking, NSLayoutManager glyph ranges and rects, the monospaced system font; NSRange returned. 0.10.1. [surface](api/surface.md)
* attribute:atIndex:effectiveRange:; colour, paragraph-style, font and link attribute values of the wrong class refused with TypeError instead of failing at draw time. [surface](api/surface.md)

## 2026-10-10

* `NSParagraphStyle` alignment, `NSMutableParagraphStyle` init / setAlignment:, `NSParagraphStyleAttributeName`: attributed text draws by its paragraph style, not the field's alignment, so a centred link needs one. [surface](api/surface.md)
* NSAttributedString, NSLinkAttributeName and NSFontAttributeName, NSTextField attributed text, selectable and editing-attributes, NSURL URLWithString / absoluteString, NSWorkspace openURL (toolkit links). [surface](api/surface.md)
* `NSWindow` makeFirstResponder: / firstResponder, `NSMenu` update: for the Edit menu (HumanInput slice 29). [surface](api/surface.md)

## 2026-10-09

* `NSEvent::pressedMouseButtons` and `CGEventSource::keyState` (`CGEventSourceKeyState`, `CGEventSourceStateID`): the button and key state AppKit's own tracking loops (controls, menus) keep the release events of. [surface](api/surface.md)
* Input for HumanInput's appkit engine and the macOS pad source (slice 19): key `NSEvent`s and the key, wheel and delta accessors, `eventWithCGEvent:` over a new `CGEvent` binding (scroll wheels, other buttons, motion deltas), `mouseLocation`, moved-event tracking and the window at a point on `NSWindow`, `NSApplicationDidResignActiveNotification`, and GameController.framework (`GCController` with wireless discovery, background events and player index; extended and micro gamepads; elements). `PHPAppKitBlockCallout` is declared in `runtime.h` for every block-taking selector. Measured on macOS 15.4.1: GameController input reaches the active app only; 15.4.x reads `shouldMonitorBackgroundEvents` back false; discovery's completion handler is never called; a `CGEvent` scroll or mouse event has window number 0 and a screen location. Linking GameController costs no measurable launch time. [surface](api/surface.md)
* `NSMenu` popUpMenuPositioningItem:atLocation:inView: and cancelTracking. For context menus (HumanInput slice 27). [surface](api/surface.md)
* `NSView` hitTest:, convertPoint:fromView:, isFlipped; `NSEvent` mouseEventWithType:…pressure:, buttonNumber. For right-click mail (HumanInput slice 26). [surface](api/surface.md)

## 2026-10-08

* Staged-window scaffold: everything a game engine's window layer asks of a bare AppKit window, no input (HumanInput comes after). Window modes (min/max/aspect, origin, frame↔content rect, zoom, minimize, native full screen + collection behavior, borderless + level, see-through/shadowless/click-through, occlusion), `NSScreen`, `CGDisplay`/`CGDisplayMode` (modes incl. HiDPI, set, capture/release, shielding level), partial redraw (`ObjCDrawView` + `setNeedsDisplayInRect:` + `NSGraphicsContext`/`CGContext`, `CGDataProvider::createDirect` reading a framebuffer in place, `CGImage::createWithImageInRect`), vsync (`CADisplayLink` + `CAFrameRateRange` + `NSRunLoop`, `NSOpenGLContext` swap interval), `NSProcessInfo` activities + `IOPMAssertion`, Dock icon. Links IOKit. Suite 199 on Homebrew PHP 8.4 NTS and ZTS. [surface](api/surface.md), [glue](architecture/glue.md)
* For the staged-window stager: `NSWindow` alphaValue (+set), `NSView` safeAreaRect, `NSApplication` requestUserAttention: / cancelUserAttentionRequest: with `NSRequestUserAttentionType`, `NSImage::initWithCGImageSize`. `ObjCStageWindow` (key status as a flag; borderless windows take focus); `NSWindow` init allocates the called class. Suite 204.
* `CGImage::create` measures a `createDirect` provider by its recorded size, not a copy; its short-provider error reads "must provide N bytes for that description, it holds M".

## 2026-10-06

* OpenGL views: `NSOpenGLPixelFormat`, `NSOpenGLContext`, `NSOpenGLView`, the `ObjCOpenGLView` trampoline (`drawRect:` calls PHP with the view's context current, then flushes), the `NSOpenGLPFA*` constants, and `NSView::setNeedsDisplay()` / `needsDisplay()`. Built with `GL_SILENCE_DEPRECATION`, linked against `OpenGL.framework`. Suite 159 on Homebrew PHP 8.4 NTS and ZTS. [surface](api/surface.md)

## 2026-10-05

* `CALayer::sublayers()` / `addSublayer()`: a layer a toolkit nests (Qt's container layer holds its `CAMetalLayer`) is reached from the view's layer. [surface](api/surface.md)
* Extension version is 0.10.2. Layers: `CALayer` (`layer`, `contentsScale`), `NSView::layer()` / `setLayer()`, `NSObject::fromPointer()` checked against the called class. [surface](api/surface.md)

## 2026-10-04

* Extension version is 0.10.1. `CFData::create()` also copies `$length` bytes at a trusted address.

## 2026-10-03

* Pixels from bytes: `CFData`, `CGDataProvider`, `CGColorSpace`, `CGImage` and their constants; `NSView::setLayerContents()` takes a `CGImage` as well as an `NSImage`; `NSWindow::backingScaleFactor()`. [surface](api/surface.md)

## 2026-10-02

* Toolkit primitives slice: view/layout/colour/font, stack and grid, controls, table, KVO + notification observers, AVKit video. [surface](api/surface.md) rows, new [layout](architecture/layout.md) and [video](architecture/video.md); delegate `@` returns now box PHP strings and numbers.
* Review fixes: delegate object returns retained (+1 autoreleased); callouts refuse foreign threads; `ObjCObserver` rolls back a refused key path; notification blocks take the 1:1 queue (`NSOperationQueue`); constructors/factories build the called class; `CMTime` carries flags/epoch; `NSRange`/`CMTime` readers checked; KVO geometry as value classes; getters for every new setter; `NSCell` + table cell/view readers. [callouts](architecture/callouts.md), [video](architecture/video.md), [layout](architecture/layout.md), [surface](api/surface.md).
* NSView content hugging / compression resistance, NSScrollView contentView, anchor inequalities, NSView visibleRect / scrollPoint:, NSFontManager, layer contents/gravity/masking + kCAGravity*, NSControlTextDidChangeNotification / NSTextDidChangeNotification, NSView menu, NSControl sendAction:to:, NSTimeZone + NSDatePicker timeZone, AVPlayer actionAtItemEnd, NSTextView/NSTableView background colour, NSTextView layout manager / text container measuring (AppKit driver containers need them). [surface](api/surface.md).

## 2026-10-01

* [Surface](api/surface.md): NSWindow, NSView, NSMenu, NSMenuItem, NSRect, NSSize, the window/menu enums, NSApplication menu and About calls; ownership note. New [glue trampolines](architecture/glue.md).

## 2026-09-30

* Bundle created with ext-appkit 0.10.0: [surface](api/surface.md), [run-loop modes](api/run-loop-modes.md), [object model](architecture/object-model.md), [callouts](architecture/callouts.md), [errors and threads](architecture/errors-and-threads.md), [build](runbooks/build.md), [adding a binding](runbooks/adding-a-binding.md).
