<?php

declare(strict_types=1);

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
    $this->app->finishLaunching();
    drainApplicationDefined($this->app);
});

it('hands back one PHP object for the shared application', function (): void {
    expect(NSApplication::sharedApplication())->toBe($this->app)
        ->and($this->app->className())->toBe('NSApplication')
        ->and($this->app->isKindOfClass('NSResponder'))->toBeTrue()
        ->and($this->app->isKindOfClass('NSEvent'))->toBeFalse()
        ->and($this->app->isKindOfClass('NoSuchClass'))->toBeFalse()
        ->and($this->app->respondsToSelector('finishLaunching'))->toBeTrue()
        ->and($this->app->pointer())->toBeGreaterThan(0);
});

it('switches activation policy and reads it back', function (): void {
    expect($this->app->setActivationPolicy(NSApplicationActivationPolicy::ACCESSORY))->toBeTrue()
        ->and($this->app->activationPolicy())->toBe(NSApplicationActivationPolicy::ACCESSORY)
        ->and($this->app->setActivationPolicy(NSApplicationActivationPolicy::PROHIBITED))->toBeTrue()
        ->and($this->app->activationPolicy())->toBe(NSApplicationActivationPolicy::PROHIBITED);
});

it('returns nil when nothing arrives within the untilDate budget', function (): void {
    $event = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::dateWithTimeIntervalSinceNow(0.03), NSDefaultRunLoopMode, true);

    expect($event)->toBeNull();
});

it('leaves an event outside the mask queued, and hands it over to its own mask', function (): void {
    $periodic = NSEvent::otherEventWithTypeLocationModifierFlagsTimestampWindowNumberContextSubtypeData1Data2(
        NSEventType::PERIODIC, new NSPoint(0.0, 0.0), 0, 0.0, 0, null, 0, 5, 6,
    );
    $this->app->postEventAtStart($periodic, false);

    $outside = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::distantPast(), NSDefaultRunLoopMode, true);
    $own = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::PERIODIC, NSDate::distantPast(), NSDefaultRunLoopMode, true);

    expect($outside)->toBeNull()
        ->and($own)->toBeInstanceOf(NSEvent::class)
        ->and($own->type())->toBe(NSEventType::PERIODIC)
        ->and($own->data1())->toBe(5)
        ->and($own->data2())->toBe(6);
});

it('delivers a posted event to a distantFuture wait', function (): void {
    $this->app->postEventAtStart(applicationDefined(41, 42), false);

    $event = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::distantFuture(), NSDefaultRunLoopMode, true);

    expect($event)->toBeInstanceOf(NSEvent::class)
        ->and($event->type())->toBe(NSEventType::APPLICATION_DEFINED)
        ->and($event->data1())->toBe(41)
        ->and($event->data2())->toBe(42);
});

it('peeks without dequeuing and dispatches with sendEvent', function (): void {
    $this->app->postEventAtStart(applicationDefined(7), false);

    $peeked = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED->value, NSDate::distantPast(), NSDefaultRunLoopMode, false);
    $taken = $this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::distantPast(), NSDefaultRunLoopMode, true);

    expect($peeked?->data1())->toBe(7)
        ->and($taken?->data1())->toBe(7)
        ->and($this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::distantPast(), NSDefaultRunLoopMode, true))->toBeNull();

    $this->app->sendEvent($taken);
    $this->app->updateWindows();
});

it('discards queued events matching a mask', function (): void {
    $this->app->postEventAtStart(applicationDefined(1), false);
    $this->app->postEventAtStart(applicationDefined(2), false);

    $this->app->discardEventsMatchingMaskBeforeEvent(NSEventMask::APPLICATION_DEFINED, null);

    expect($this->app->nextEventMatchingMaskUntilDateInModeDequeue(NSEventMask::APPLICATION_DEFINED, NSDate::distantPast(), NSDefaultRunLoopMode, true))->toBeNull();
});

it('runs its own loop until stopped from inside it', function (): void {
    [$read, $write] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $app = $this->app;

    $fd = CFFileDescriptor::create(null, streamDescriptor($read), false, function () use ($app): void {
        $app->stop(null);
        $app->postEventAtStart(applicationDefined(), false);
    });
    $fd->enableCallBacks(kCFFileDescriptorReadCallBack);
    $source = $fd->createRunLoopSource(null, 0);
    CFRunLoop::getMain()->addSource($source, kCFRunLoopCommonModes);

    fwrite($write, 'x');
    $app->run();

    expect($app->isRunning())->toBeFalse();

    $fd->invalidate();
});

it('asks its delegate before terminating, and stays when the delegate cancels', function (): void {
    $asked = 0;
    $delegate = new ObjCDelegate('NSApplicationDelegate');
    $delegate->on('applicationShouldTerminate:', function (NSApplication $sender) use (&$asked): int {
        $asked++;

        return NSApplicationTerminateReply::CANCEL->value;
    });
    $this->app->setDelegate($delegate);

    // A menu item with no target sends terminate: up the responder chain to the application, as Cmd+Q
    // and the Dock's Quit do.
    $menu = NSMenu::initWithTitle('terminate');
    $menu->addItem(NSMenuItem::initWithTitleActionKeyEquivalent('Quit', 'terminate:', 'q'));
    $menu->performActionForItemAtIndex(0);
    $this->app->setDelegate(null);

    expect($asked)->toBe(1)
        ->and($this->app->delegate())->toBeNull();
});
