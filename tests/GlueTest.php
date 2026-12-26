<?php

declare(strict_types=1);

it('builds a delegate for a known protocol only', function (): void {
    $delegate = new ObjCDelegate('NSWindowDelegate');

    expect($delegate->protocolName())->toBe('NSWindowDelegate')
        ->and($delegate->className())->toBe('PHPAppKitDelegate')
        ->and($delegate->respondsToSelector('windowWillClose:'))->toBeFalse()
        ->and(fn () => new ObjCDelegate('NoSuchProtocol'))->toThrow(ValueError::class);
});

it('answers only the selectors it was given handlers for', function (): void {
    $delegate = new ObjCDelegate('NSWindowDelegate');
    $delegate->on('windowWillClose:', fn () => null);

    expect($delegate->respondsToSelector('windowWillClose:'))->toBeTrue()
        ->and($delegate->respondsToSelector('windowDidResize:'))->toBeFalse();

    $delegate->off('windowWillClose:');
    expect($delegate->respondsToSelector('windowWillClose:'))->toBeFalse();
});

it('accepts a selector outside the protocol, which nothing sends, and rejects non-callables', function (): void {
    $delegate = new ObjCDelegate('NSWindowDelegate');
    $delegate->on('noSuchSelector:', fn () => null);

    expect($delegate->protocolName())->toBe('NSWindowDelegate')
        ->and(fn () => $delegate->on('windowWillClose:', 'no_such_function'))->toThrow(TypeError::class)
        ->and(fn () => new ObjCTarget('no_such_function'))->toThrow(TypeError::class);
});

it('answers the selectors of every protocol it was made for', function (): void {
    NSApplication::sharedApplication();
    $delegate = new ObjCDelegate('NSWindowDelegate', 'NSDraggingDestination');
    $seen = [];
    $delegate->on('windowWillClose:', function (NSNotification $notification) use (&$seen): void {
        $seen[] = ['windowWillClose:', $notification->object()];
    });
    $delegate->on('concludeDragOperation:', function (?NSObject $sender) use (&$seen): void {
        $seen[] = ['concludeDragOperation:', $sender];
    });

    expect($delegate->protocolName())->toBe('NSWindowDelegate')
        ->and($delegate->respondsToSelector('windowWillClose:'))->toBeTrue()
        ->and($delegate->respondsToSelector('concludeDragOperation:'))->toBeTrue()
        ->and($delegate->respondsToSelector('draggingEntered:'))->toBeFalse();

    // sendAction:to: sends the delegate a real message with one object argument, as a drag's messages have:
    // the selector is only in the second protocol, so its signature comes from there.
    $button = NSButton::initWithFrame(new NSRect(0.0, 0.0, 10.0, 10.0));
    $button->sendActionTo('concludeDragOperation:', $delegate);
    $window = newWindow();
    $window->setDelegate($delegate);
    $window->close();
    $window->setDelegate(null);

    expect($seen)->toBe([['concludeDragOperation:', $button], ['windowWillClose:', $window]]);
});

it('raises for a protocol it does not know in any place', function (): void {
    expect(fn () => new ObjCDelegate('NoSuchProtocol', 'NSWindowDelegate'))->toThrow(ValueError::class)
        ->and(fn () => new ObjCDelegate('NSWindowDelegate', 'NoSuchProtocol'))->toThrow(AppKitException::class, 'NSInvalidArgumentException')
        ->and(fn () => new ObjCDelegate('NSWindowDelegate', 'NSDraggingDestination', 'NoSuchProtocol'))->toThrow(AppKitException::class, 'NSInvalidArgumentException');
});

it('has no signature for a selector of a protocol it was not made for', function (): void {
    NSApplication::sharedApplication();
    $delegate = new ObjCDelegate('NSWindowDelegate');
    $calls = 0;
    $delegate->on('concludeDragOperation:', function () use (&$calls): void {
        $calls++;
    });
    $button = NSButton::initWithFrame(new NSRect(0.0, 0.0, 10.0, 10.0));

    expect(fn () => $button->sendActionTo('concludeDragOperation:', $delegate))->toThrow(AppKitException::class, 'unrecognized selector')
        ->and($calls)->toBe(0);
});

it('hands a delegate a struct argument and writes its struct answer back (windowWillUseStandardFrame:defaultFrame:)', function (): void {
    NSApplication::sharedApplication();
    $window = newWindow(200, 100);
    // zoom: keeps the frame inside the screen's visible frame (clear of the menu bar and the Dock), so the answer lies within it
    $visible = $window->screen()->visibleFrame();
    $answer = new NSRect($visible->x + 40.0, $visible->y + 60.0, 360.0, 240.0);
    $delegate = new ObjCDelegate('NSWindowDelegate');
    $seen = [];
    $delegate->on('windowWillUseStandardFrame:defaultFrame:', function (NSWindow $sender, NSRect $default) use (&$seen, $answer): NSRect {
        $seen[] = [$sender, $default];

        return $answer;
    });
    // zoom: asks the delegate for the standard frame (windowWillResize:toSize: is sent only during a live resize by the user):
    // the delegate sees AppKit's default frame and the window takes the frame it answers.
    $window->setDelegate($delegate);
    $window->zoom(null);

    expect($seen)->not->toBeEmpty()
        ->and($seen[0][0])->toBe($window)
        ->and($seen[0][1])->toBeInstanceOf(NSRect::class)
        ->and($seen[0][1]->width)->toBeGreaterThan(0.0)
        ->and([$window->frame()->x, $window->frame()->y, $window->frame()->width, $window->frame()->height])->toBe([$answer->x, $answer->y, $answer->width, $answer->height]);
    $window->setDelegate(null);
    $window->close();
});

it('hands a delegate NSRange arguments and writes its NSRange answer back', function (): void {
    $scroll = NSTextView::scrollableTextView();
    $text = $scroll->documentView();
    $text->setString('selectable text');
    $delegate = new ObjCDelegate('NSTextViewDelegate');
    $seen = [];
    $delegate->on('textView:willChangeSelectionFromCharacterRange:toCharacterRange:', function (NSTextView $view, NSRange $old, NSRange $new) use (&$seen): NSRange {
        $seen[] = [$old->location, $old->length, $new->location, $new->length];

        return new NSRange($new->location, 1);
    });
    $text->setDelegate($delegate);
    $text->setSelectedRange(new NSRange(2, 5));

    expect($seen)->not->toBeEmpty()
        // setString: left the selection at the end of the 15 characters.
        ->and(end($seen))->toBe([15, 0, 2, 5])
        ->and([$text->selectedRange()->location, $text->selectedRange()->length])->toBe([2, 1]);
    $text->setDelegate(null);
});

it('marshals About options to an NSDictionary and rejects other values', function (): void {
    $app = NSApplication::sharedApplication();

    expect(fn () => $app->orderFrontStandardAboutPanelWithOptions(['ApplicationName' => 'X', 'Bad' => []]))->toThrow(TypeError::class)
        ->and(fn () => $app->orderFrontStandardAboutPanelWithOptions([0 => 'X']))->toThrow(ValueError::class);
});

it('observes a key path and a notification', function (): void {
    $app = NSApplication::sharedApplication();
    $window = NSWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(0, 0, 200, 100), NSWindowStyleMask::TITLED->value, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);
    $seen = [];
    $observer = new ObjCObserver(function (string $path, NSObject $object, array $change, int $context) use (&$seen): void {
        $seen[] = [$path, $change, $context];
    });
    $observer->observe($window, 'title', ObjCObserver::OPTION_NEW | ObjCObserver::OPTION_OLD, 7);
    $window->setTitle('Changed');
    $observer->stop($window, 'title', 7);
    $window->setTitle('Unseen');

    $resized = 0;
    $center = NSNotificationCenter::defaultCenter();
    $token = $center->addObserverForNameObjectQueueUsingBlock(NSWindowDidResizeNotification, $window, NSOperationQueue::mainQueue(), function (NSNotification $n) use (&$resized, $window): void {
        expect($n->name())->toBe(NSWindowDidResizeNotification)
            ->and($n->object())->toBe($window);
        $resized++;
    });
    $window->setContentSize(new NSSize(300.0, 150.0));
    $center->removeObserver($token);
    $window->setContentSize(new NSSize(310.0, 150.0));

    // KVO's whole change dictionary: the kind (NSKeyValueChangeSetting = 1) beside new and old, and the registered context.
    expect($seen)->toHaveCount(1)
        ->and($seen[0][0])->toBe('title')
        ->and($seen[0][1])->toEqualCanonicalizing(['kind' => 1, 'new' => 'Changed', 'old' => ''])
        ->and($seen[0][2])->toBe(7)
        ->and($resized)->toBe(1)
        ->and(NSViewFrameDidChangeNotification)->toBe('NSViewFrameDidChangeNotification');
    $window->close();
});

it('hands PHP the prior notification as well when asked', function (): void {
    $window = NSWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(0, 0, 200, 100), NSWindowStyleMask::TITLED->value, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);
    $window->setTitle('Before');
    $seen = [];
    $observer = new ObjCObserver(function (string $path, NSObject $object, array $change) use (&$seen): void {
        $seen[] = [$change['new'] ?? null, $change['old'] ?? null];
    });
    $observer->observe($window, 'title', ObjCObserver::OPTION_PRIOR | ObjCObserver::OPTION_NEW | ObjCObserver::OPTION_OLD, 0);
    $window->setTitle('After');
    $observer->stop($window, 'title', 0);

    expect(ObjCObserver::OPTION_PRIOR)->toBe(8)
        ->and([ObjCObserver::OPTION_NEW, ObjCObserver::OPTION_OLD, ObjCObserver::OPTION_INITIAL])->toBe([1, 2, 4])
        ->and($seen)->toBe([[null, 'Before'], ['After', 'Before']]);
    $window->close();
});

it('registers a pair as often as observed, removes what a freed observer still observed, and lets KVO refuse a stop', function (): void {
    NSApplication::sharedApplication();
    $window = newWindow();
    $calls = 0;
    $observer = new ObjCObserver(function () use (&$calls): void {
        $calls++;
    });
    $observer->observe($window, 'title', ObjCObserver::OPTION_NEW, 0);
    $observer->observe($window, 'title', ObjCObserver::OPTION_NEW, 0);
    $window->setTitle('twice');

    expect($calls)->toBe(2);
    $observer->stop($window, 'title', 0);
    $observer->stop($window, 'title', 0);
    expect(fn () => $observer->stop($window, 'title', 0))->toThrow(AppKitException::class, 'NSRangeException');

    $observer->observe($window, 'title', ObjCObserver::OPTION_NEW, 0);
    unset($observer);
    gc_collect_cycles();
    $window->setTitle('nobody listening');
    $window->close();

    expect($window->title())->toBe('nobody listening');
});

it('forgets a key path AppKit refused to observe', function (): void {
    NSApplication::sharedApplication();
    $view = NSView::initWithFrame(new NSRect(0, 0, 10, 10));
    $observer = new ObjCObserver(fn () => null);

    expect(fn () => $observer->observe($view, 'titel', ObjCObserver::OPTION_NEW | ObjCObserver::OPTION_INITIAL, 0))->toThrow(AppKitException::class)
        ->and(fn () => $observer->stop($view, 'titel', 0))->toThrow(AppKitException::class, 'NSRangeException');

    unset($observer);
    gc_collect_cycles();
    expect($view->isHidden())->toBeFalse();
});

it('hands geometry changes to PHP as value classes', function (): void {
    NSApplication::sharedApplication();
    $view = NSView::initWithFrame(new NSRect(0, 0, 10, 10));
    $changes = [];
    $observer = new ObjCObserver(function (string $path, NSObject $object, array $change) use (&$changes): void {
        $changes[] = $change['new'];
    });
    $observer->observe($view, 'frame', ObjCObserver::OPTION_NEW, 0);
    $view->setFrame(new NSRect(1.0, 2.0, 3.0, 4.0));
    $observer->stop($view, 'frame', 0);

    expect($changes[0])->toBeInstanceOf(NSRect::class)
        ->and([$changes[0]->x, $changes[0]->y, $changes[0]->width, $changes[0]->height])->toBe([1.0, 2.0, 3.0, 4.0]);
});

it('enters PHP only on the thread that registered the callable', function (): void {
    NSApplication::sharedApplication();
    $center = NSNotificationCenter::defaultCenter();
    $calls = 0;
    $count = function () use (&$calls): void {
        $calls++;
    };

    $background = NSOperationQueue::init();
    $offThread = $center->addObserverForNameObjectQueueUsingBlock('VenusianAppKitTestNotification', null, $background, $count);
    $center->postNotificationNameObject('VenusianAppKitTestNotification', null);
    $background->waitUntilAllOperationsAreFinished();
    $center->removeObserver($offThread);
    expect($calls)->toBe(0);

    $onMain = $center->addObserverForNameObjectQueueUsingBlock('VenusianAppKitTestNotification', null, NSOperationQueue::mainQueue(), $count);
    $center->postNotificationNameObject('VenusianAppKitTestNotification', null);
    $center->removeObserver($onMain);
    expect($calls)->toBe(1);
});

it('names the text-change notifications a control and a text view tell their delegates', function (): void {
    expect(NSControlTextDidChangeNotification)->toBe('NSControlTextDidChangeNotification')
        ->and(NSTextDidChangeNotification)->toBe('NSTextDidChangeNotification');
});

it('answers NSWindow\'s own key and main status until a handler answers instead', function (): void {
    $app = NSApplication::sharedApplication();
    $app->finishLaunching();
    $app->setActivationPolicy(NSApplicationActivationPolicy::REGULAR);
    $app->activateIgnoringOtherApps(true);
    $window = ObjCStageWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(200.0, 200.0, 160.0, 120.0), NSWindowStyleMask::BORDERLESS, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);

    // No handler: a borderless window answers NO, as NSWindow does.
    expect($window)->toBeInstanceOf(NSWindow::class)
        ->and([$window->canBecomeKeyWindow(), $window->canBecomeMainWindow()])->toBe([false, false]);

    $asked = [];
    $window->on('canBecomeKeyWindow', function () use (&$asked): bool {
        $asked[] = 'key';

        return true;
    });
    $window->on('canBecomeMainWindow', fn (): bool => false);
    $window->makeKeyAndOrderFront(null);
    pumpUntil($app, fn (): bool => $window->isKeyWindow(), 2.0);
    expect([$window->canBecomeKeyWindow(), $window->canBecomeMainWindow()])->toBe([true, false])
        ->and($window->isKeyWindow())->toBeTrue()
        ->and($asked)->toContain('key');

    $window->orderOut(null);
    $window->off('canBecomeKeyWindow');
    $window->makeKeyAndOrderFront(null);
    pumpFor($app, 0.2);
    expect($window->canBecomeKeyWindow())->toBeFalse()
        ->and($window->isKeyWindow())->toBeFalse()
        ->and(method_exists($window, 'setCanBecomeKey'))->toBeFalse();

    $window->close();
});

it('lets a focus view take first responder only while its handler answers yes', function (): void {
    $window = NSWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(200.0, 200.0, 160.0, 120.0), NSWindowStyleMask::TITLED, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);
    $view = ObjCFocusView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 80.0));
    $window->contentView()->addSubview($view);

    // No handler: an NSView answers NO. (makeFirstResponder: does not ask; a click and Tab do.)
    expect($view)->toBeInstanceOf(NSView::class)
        ->and($view->acceptsFirstResponder())->toBeFalse();

    $asked = 0;
    $view->on('acceptsFirstResponder', function () use (&$asked): bool {
        $asked++;

        return true;
    });
    expect($view->acceptsFirstResponder())->toBeTrue()
        ->and($asked)->toBe(1);

    $view->off('acceptsFirstResponder');
    expect($view->acceptsFirstResponder())->toBeFalse();
    $window->close();
});

it('hands a key window\'s keyDown: to PHP, and to NSWindow when PHP declines', function (): void {
    $app = NSApplication::sharedApplication();
    $app->finishLaunching();
    $app->setActivationPolicy(NSApplicationActivationPolicy::REGULAR);
    $app->activateIgnoringOtherApps(true);
    $window = ObjCKeyWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(200.0, 200.0, 240.0, 120.0), NSWindowStyleMask::TITLED, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);
    $field = NSTextField::initWithFrame(new NSRect(10.0, 40.0, 200.0, 24.0));
    $window->contentView()->addSubview($field);
    $window->setAutorecalculatesKeyViewLoop(true);
    $window->makeKeyAndOrderFront(null);
    pumpUntil($app, fn (): bool => $window->isKeyWindow(), 2.0);
    $window->makeFirstResponder(null);
    $key = static fn (int $code): NSEvent => NSEvent::eventWithCGEvent(CGEvent::createKeyboardEvent(null, $code, true));

    expect($window)->toBeInstanceOf(NSWindow::class);

    $seen = [];
    $window->on('keyDown:', function (NSEvent $event) use (&$seen): bool {
        $seen[] = $event->keyCode();

        // Tab (key code 48) is declined: NSWindow moves along the key-view loop.
        return $event->keyCode() !== 48;
    });
    $app->sendEvent($key(96));
    expect($seen)->toBe([96]);

    $app->sendEvent($key(48));
    expect($seen)->toBe([96, 48])
        ->and($window->firstResponder()?->delegate())->toBe($field);

    $window->off('keyDown:');
    $window->makeFirstResponder(null);
    $app->sendEvent($key(96));
    expect($seen)->toBe([96, 48]);
    $window->close();
});

/** A key window with a focus view as first responder, the app active; [$app, $window, $view]. */
function focusViewWindow(): array
{
    $app = NSApplication::sharedApplication();
    $app->finishLaunching();
    $app->setActivationPolicy(NSApplicationActivationPolicy::REGULAR);
    $app->activateIgnoringOtherApps(true);
    $window = ObjCKeyWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(200.0, 200.0, 240.0, 120.0), NSWindowStyleMask::TITLED, NSBackingStoreType::BUFFERED, false);
    $window->setReleasedWhenClosed(false);
    $view = ObjCFocusView::initWithFrame(new NSRect(0.0, 0.0, 200.0, 100.0));
    $window->contentView()->addSubview($view);
    $view->on('acceptsFirstResponder', static fn (): bool => true);
    $window->makeKeyAndOrderFront(null);
    pumpUntil($app, fn (): bool => $window->isKeyWindow(), 2.0);
    $window->makeFirstResponder($view);
    // The view's input context activates on the next run-loop pass; before that, interpretKeyEvents: inserts nothing.
    pumpFor($app, 0.1);

    return [$app, $window, $view];
}

/** A key event from Quartz: code, flags, down or up. */
function focusViewKey(int $code, int $flags = 0, bool $down = true): NSEvent
{
    $event = CGEvent::createKeyboardEvent(null, $code, $down);
    $event->setFlags($flags);

    return NSEvent::eventWithCGEvent($event);
}

it('hands a focus view\'s keyDown: to PHP, and to the window when PHP declines', function (): void {
    [$app, $window, $view] = focusViewWindow();
    $seen = [];
    $window_saw = [];
    $view->on('keyDown:', function (NSEvent $event) use (&$seen): bool {
        $seen[] = $event->keyCode();

        return $event->keyCode() !== 48;
    });
    $window->on('keyDown:', function (NSEvent $event) use (&$window_saw): bool {
        $window_saw[] = $event->keyCode();

        return true;
    });

    $app->sendEvent(focusViewKey(0));
    expect($seen)->toBe([0])
        ->and($window_saw)->toBe([]);

    // Declined: NSView's keyDown: passes it up the responder chain to the window.
    $app->sendEvent(focusViewKey(48));
    expect($seen)->toBe([0, 48])
        ->and($window_saw)->toBe([48]);

    $view->off('keyDown:');
    $app->sendEvent(focusViewKey(0));
    expect($seen)->toBe([0, 48])
        ->and($window_saw)->toBe([48, 0]);
    $window->off('keyDown:');
    $window->close();
});

it('hands a focus view\'s keyUp: and flagsChanged: to PHP', function (): void {
    [$app, $window, $view] = focusViewWindow();
    $ups = [];
    $flags = [];
    $view->on('keyUp:', function (NSEvent $event) use (&$ups): bool {
        $ups[] = $event->keyCode();

        return true;
    });
    $view->on('flagsChanged:', function (NSEvent $event) use (&$flags): bool {
        $flags[] = [$event->keyCode(), $event->modifierFlags() & NSEventModifierFlags::SHIFT->value];

        return true;
    });

    $app->sendEvent(focusViewKey(0, 0, false));
    expect($ups)->toBe([0]);

    $app->sendEvent(focusViewKey(56, NSEventModifierFlags::SHIFT->value));
    $app->sendEvent(focusViewKey(56, 0, false));
    expect($flags)->toBe([[56, NSEventModifierFlags::SHIFT->value], [56, 0]]);

    $view->off('keyUp:');
    $view->off('flagsChanged:');
    $window->close();
});

/** A mouse event in $window at (50, 40) of its base coordinates. */
function focusViewMouse(NSWindow $window, NSEventType $type): NSEvent
{
    return NSEvent::mouseEventWithTypeLocationModifierFlagsTimestampWindowNumberContextEventNumberClickCountPressure(
        $type, new NSPoint(50.0, 40.0), 0, 0.0, $window->windowNumber(), null, 0, 1, 1.0,
    );
}

it('hands a focus view a button\'s press, drag and release, and NSView when PHP declines', function (string $button, array $types): void {
    [$app, $window, $outer] = focusViewWindow();
    try {
        $view = ObjCFocusView::initWithFrame(new NSRect(20.0, 10.0, 100.0, 60.0));
        $outer->addSubview($view);
        $selectors = array_map(static fn (string $phase): string => $button.$phase.':', ['Down', 'Dragged', 'Up']);
        $takes = true;
        $seen = [];
        $passed = [];
        foreach ($selectors as $selector) {
            $view->on($selector, function (NSEvent $event) use (&$seen, &$takes, $selector): bool {
                $seen[] = [$selector, $event->type(), $event->locationInWindow()->x, $event->locationInWindow()->y];

                return $takes;
            });
            // NSView's own passes the event to the next responder: here the superview, a focus view too.
            $outer->on($selector, function (NSEvent $event) use (&$passed, $selector): bool {
                $passed[] = [$selector, $event->type()];

                return true;
            });
        }
        $send = function () use ($app, $window, $types): void {
            foreach ($types as $type) {
                $app->sendEvent(focusViewMouse($window, $type));
            }
        };

        $send();
        $forwarded = array_map(static fn (string $selector, NSEventType $type): array => [$selector, $type, 50.0, 40.0], $selectors, $types);
        expect($seen)->toBe($forwarded)
            ->and($passed)->toBe([]);

        $takes = false;
        $send();
        $up = array_map(static fn (string $selector, NSEventType $type): array => [$selector, $type], $selectors, $types);
        expect($seen)->toBe([...$forwarded, ...$forwarded])
            ->and($passed)->toBe($up);

        foreach ($selectors as $selector) {
            $view->off($selector);
        }
        $send();
        expect($seen)->toHaveCount(6)
            ->and($passed)->toBe([...$up, ...$up]);
    } finally {
        $window->close();
    }
})->with([
    'left' => ['mouse', [NSEventType::LEFT_MOUSE_DOWN, NSEventType::LEFT_MOUSE_DRAGGED, NSEventType::LEFT_MOUSE_UP]],
    'right' => ['rightMouse', [NSEventType::RIGHT_MOUSE_DOWN, NSEventType::RIGHT_MOUSE_DRAGGED, NSEventType::RIGHT_MOUSE_UP]],
    'other' => ['otherMouse', [NSEventType::OTHER_MOUSE_DOWN, NSEventType::OTHER_MOUSE_DRAGGED, NSEventType::OTHER_MOUSE_UP]],
]);

it('hands a focus view a move, an entry, an exit and a scroll, and NSView when PHP declines', function (string $method): void {
    NSApplication::sharedApplication();
    $outer = ObjCFocusView::initWithFrame(new NSRect(0.0, 0.0, 200.0, 100.0));
    $view = ObjCFocusView::initWithFrame(new NSRect(20.0, 10.0, 100.0, 60.0));
    $outer->addSubview($view);
    // AppKit routes these for a real pointer only: the view is sent the message itself.
    $event = $method === 'scrollWheel'
        ? NSEvent::eventWithCGEvent(CGEvent::createScrollWheelEvent2(null, CGScrollEventUnit::PIXEL, 1, 4, 0, 0))
        : NSEvent::mouseEventWithTypeLocationModifierFlagsTimestampWindowNumberContextEventNumberClickCountPressure(
            NSEventType::MOUSE_MOVED, new NSPoint(50.0, 40.0), 0, 0.0, 0, null, 0, 0, 0.0,
        );
    $takes = true;
    $seen = [];
    $passed = [];
    $view->on($method.':', function (NSEvent $given) use (&$seen, &$takes): bool {
        $seen[] = $given;

        return $takes;
    });
    $outer->on($method.':', function (NSEvent $given) use (&$passed): bool {
        $passed[] = $given;

        return true;
    });

    $view->$method($event);
    expect($seen)->toBe([$event])
        ->and($passed)->toBe([]);

    $takes = false;
    $view->$method($event);
    expect($seen)->toBe([$event, $event])
        ->and($passed)->toBe([$event]);

    $view->off($method.':');
    $view->$method($event);
    expect($seen)->toHaveCount(2)
        ->and($passed)->toBe([$event, $event]);
})->with(['mouseMoved', 'mouseEntered', 'mouseExited', 'scrollWheel']);

it('asks a focus view for its cursor rectangles when the window\'s are invalidated', function (): void {
    [$app, $window, $view] = focusViewWindow();
    try {
        $asked = 0;
        $view->on('resetCursorRects', function () use (&$asked, $view): bool {
            $asked++;
            $view->addCursorRectCursor(new NSRect(0.0, 0.0, 50.0, 50.0), NSCursor::pointingHandCursor());

            return true;
        });

        $window->invalidateCursorRectsForView($view);
        expect(pumpUntil($app, function () use (&$asked): bool {
            return $asked > 0;
        }, 2.0))->toBeTrue();

        // Off: NSView's own is called and PHP is not asked again.
        $view->off('resetCursorRects');
        $before = $asked;
        $window->invalidateCursorRectsForView($view);
        pumpFor($app, 0.1);
        expect($asked)->toBe($before);
    } finally {
        $window->close();
    }
});

it('composes a dead key through the focus view\'s marked text and commits the result to insertText:', function (): void {
    [$app, $window, $view] = focusViewWindow();
    $text = [];
    $view->on('keyDown:', function (NSEvent $event) use ($view): bool {
        $view->interpretKeyEvents([$event]);

        return true;
    });
    $view->on('insertText:replacementRange:', function (string $string) use (&$text): bool {
        $text[] = $string;

        return true;
    });
    // Option+e: the acute dead key is held as marked text inside the glue; nothing commits yet.
    $app->sendEvent(focusViewKey(14, NSEventModifierFlags::OPTION->value));
    expect($text)->toBe([]);

    $app->sendEvent(focusViewKey(14));
    expect($text)->toBe(['é']);

    $view->off('keyDown:');
    $view->off('insertText:replacementRange:');
    $window->close();
});

it('answers a standard edit action only while PHP handles it, and hands it to PHP with its sender', function (string $action): void {
    [$app, $window, $view] = focusViewWindow();
    $window->makeFirstResponder($view);
    $menu = NSMenu::initWithTitle('Edit');
    $item = NSMenuItem::initWithTitleActionKeyEquivalent('Item', $action, '');
    $menu->addItem($item);

    // No handler: the view does not answer the action, so AppKit greys an item that sends it.
    $menu->update();
    expect($view->respondsToSelector($action))->toBeFalse()
        ->and($item->isEnabled())->toBeFalse();

    $senders = [];
    $view->on($action, function (?NSObject $sender) use (&$senders): bool {
        $senders[] = $sender;

        return true;
    });
    $menu->update();
    $menu->performActionForItemAtIndex(0);

    expect($view->respondsToSelector($action))->toBeTrue()
        ->and($item->isEnabled())->toBeTrue()
        ->and($senders)->toHaveCount(1)
        ->and($senders[0])->toBe($item);

    $view->off($action);
    $window->close();
})->with(['cut:', 'copy:', 'paste:', 'selectAll:', 'undo:', 'redo:']);

it('answers NSClipView\'s own isFlipped until a handler answers instead, and a scroll view takes it as its content view', function (): void {
    $clip = ObjCClipView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));

    expect($clip)->toBeInstanceOf(NSClipView::class)
        ->and($clip->isFlipped())->toBeFalse();

    $clip->on('isFlipped', fn (): bool => true);
    expect($clip->isFlipped())->toBeTrue();

    $scroll = NSScrollView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));
    $scroll->setContentView($clip);
    expect($scroll->contentView())->toBeInstanceOf(ObjCClipView::class)
        ->and($scroll->contentView()->isFlipped())->toBeTrue();

    $clip->off('isFlipped');
    expect($clip->isFlipped())->toBeFalse();

    // Freed with a handler set and a document in it: AppKit asks isFlipped as it lets the document go.
    $held = NSScrollView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));
    $flipped = ObjCClipView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));
    $flipped->on('isFlipped', fn (): bool => true);
    $held->setContentView($flipped);
    $held->setDocumentView(NSView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 300.0)));
    unset($flipped, $held);
    expect(gc_collect_cycles())->toBeGreaterThanOrEqual(0);
});
