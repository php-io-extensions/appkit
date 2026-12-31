<?php

declare(strict_types=1);

it('hands back one PHP object per run loop', function (): void {
    expect(CFRunLoop::getMain())->toBe(CFRunLoop::getMain())
        ->and(CFRunLoop::getCurrent())->toBe(CFRunLoop::getMain())
        ->and(CFRunLoop::getMain()->getTypeID())->toBeGreaterThan(0)
        ->and(CFRunLoop::getMain()->isWaiting())->toBeFalse();
});

it('answers FINISHED for a run in a mode with nothing in it', function (): void {
    // A mode no source, timer or observer was added to: the default mode holds AppKit's sources once the app has launched
    $result = CFRunLoop::runInMode('appkit.tests.empty', 0.02, true);

    expect($result)->toBe(CFRunLoopRunResult::FINISHED);
});

it('adds a source to the common modes, not to a mode named after them', function (): void {
    [$read] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $fd = CFFileDescriptor::create(null, streamDescriptor($read), false, fn () => null);
    $source = $fd->createRunLoopSource(null, 0);
    $loop = CFRunLoop::getMain();

    $loop->addSource($source, kCFRunLoopCommonModes);

    // Registered under a mode literally named "kCFRunLoopCommonModes", the default mode would not see it.
    expect($loop->containsSource($source, kCFRunLoopDefaultMode))->toBeTrue();

    $loop->removeSource($source, kCFRunLoopCommonModes);

    expect($loop->containsSource($source, kCFRunLoopDefaultMode))->toBeFalse();

    $fd->invalidate();
});

it('calls back when the descriptor turns readable and ends the run', function (): void {
    [$read, $write] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $calls = [];

    $fd = CFFileDescriptor::create(null, streamDescriptor($read), false, function (CFFileDescriptor $f, int $types) use (&$calls): void {
        $calls[] = [$f, $types];
    });
    $fd->enableCallBacks(kCFFileDescriptorReadCallBack);
    $source = $fd->createRunLoopSource(null, 0);
    // A mode of its own: in the default mode a run can return for one of AppKit's sources instead
    CFRunLoop::getMain()->addSource($source, 'appkit.tests.descriptor');

    fwrite($write, 'x');
    $result = CFRunLoop::runInMode('appkit.tests.descriptor', PHP_FLOAT_MAX, true);

    expect($result)->toBe(CFRunLoopRunResult::HANDLED_SOURCE)
        ->and($calls)->toHaveCount(1)
        ->and($calls[0][0])->toBe($fd)
        ->and($calls[0][1])->toBe(kCFFileDescriptorReadCallBack);

    // Callbacks are one-shot until re-enabled.
    $result = CFRunLoop::runInMode('appkit.tests.descriptor', 0.02, true);
    expect($calls)->toHaveCount(1);

    $fd->enableCallBacks(kCFFileDescriptorReadCallBack);
    CFRunLoop::runInMode('appkit.tests.descriptor', PHP_FLOAT_MAX, true);
    expect($calls)->toHaveCount(2);

    $fd->invalidate();
    expect($fd->isValid())->toBeFalse()
        ->and($source->isValid())->toBeFalse();
});

it('reports the descriptor it watches', function (): void {
    [$read] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $native = streamDescriptor($read);
    $fd = CFFileDescriptor::create(CFAllocator::getDefault(), $native, false, fn () => null);

    expect($native)->toBeGreaterThan(2)
        ->and($fd->getNativeDescriptor())->toBe($native)
        ->and($fd->createRunLoopSource(CFAllocator::getDefault(), 0))->toBeInstanceOf(CFRunLoopSource::class);
});

it('takes the native CFFileDescriptor parameters', function (): void {
    $create = new ReflectionMethod(CFFileDescriptor::class, 'create');
    $source = new ReflectionMethod(CFFileDescriptor::class, 'createRunLoopSource');

    expect(array_map(fn (ReflectionParameter $p) => $p->getType().' $'.$p->getName(), $create->getParameters()))
        ->toBe(['?CFAllocator $allocator', 'int $fd', 'bool $closeOnInvalidate', 'callable $callout'])
        ->and(array_map(fn (ReflectionParameter $p) => $p->getType().' $'.$p->getName(), $source->getParameters()))
        ->toBe(['?CFAllocator $allocator', 'int $order']);
});

it('lets an exception thrown by the callout surface from the run', function (): void {
    [$read, $write] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $fd = CFFileDescriptor::create(null, streamDescriptor($read), false, function (): never {
        throw new LogicException('from the callout');
    });
    $fd->enableCallBacks(kCFFileDescriptorReadCallBack);
    CFRunLoop::getMain()->addSource($fd->createRunLoopSource(null, 0), 'appkit.tests.descriptor');
    fwrite($write, 'x');

    try {
        expect(fn () => CFRunLoop::runInMode('appkit.tests.descriptor', PHP_FLOAT_MAX, true))->toThrow(LogicException::class, 'from the callout');
    } finally {
        $fd->invalidate();
    }
});

it('keeps calling back after PHP drops its handles while the run loop holds the source', function (): void {
    [$read, $write] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);
    $calls = 0;

    (function () use ($read, &$calls): void {
        $fd = CFFileDescriptor::create(null, streamDescriptor($read), false, function () use (&$calls): void {
            $calls++;
        });
        $fd->enableCallBacks(kCFFileDescriptorReadCallBack);
        CFRunLoop::getMain()->addSource($fd->createRunLoopSource(null, 0), 'appkit.tests.descriptor');
    })();

    fwrite($write, 'x');
    CFRunLoop::runInMode('appkit.tests.descriptor', PHP_FLOAT_MAX, true);

    expect($calls)->toBe(1);

    fread($read, 1);
});

it('passes a negative descriptor to Core Foundation, which makes nothing', function (): void {
    expect(CFFileDescriptor::create(null, -1, false, fn () => null))->toBeNull();
});

it('takes the descriptor as an int only', function (mixed $fd): void {
    expect(fn () => CFFileDescriptor::create(null, $fd, false, fn () => null))->toThrow(TypeError::class);
})->with([
    'string' => ['3'],
    'stream' => [fn () => stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0)[0]],
    'object' => [new stdClass()],
]);

it('calls an observer at the activities it asked for, in the mode it was added to', function (): void {
    $seen = [];
    $observer = CFRunLoopObserver::create(null, kCFRunLoopEntry | kCFRunLoopExit, true, 7, function (CFRunLoopObserver $observer, int $activity) use (&$seen): void {
        $seen[] = $activity;
    });
    $loop = CFRunLoop::getMain();

    expect($observer)->toBeInstanceOf(CFRunLoopObserver::class)
        ->and($observer->getActivities())->toBe(kCFRunLoopEntry | kCFRunLoopExit)
        ->and($observer->doesRepeat())->toBeTrue()
        ->and($observer->getOrder())->toBe(7)
        ->and($observer->isValid())->toBeTrue()
        ->and($loop->containsObserver($observer, 'appkit.tests.observer'))->toBeFalse();

    $loop->addObserver($observer, 'appkit.tests.observer');
    // A run loop leaves a mode with no source or timer in it without running, and calls no observer: a timer
    // that is not due gives the mode something to wait on.
    $timer = NSTimer::timerWithTimeIntervalTargetSelectorUserInfoRepeats(3600.0, new ObjCTarget(fn () => null), ObjCTarget::ACTION, null, false);
    NSRunLoop::mainRunLoop()->addTimerForMode($timer, 'appkit.tests.observer');

    expect($loop->containsObserver($observer, 'appkit.tests.observer'))->toBeTrue();

    // Another mode's run does not reach it.
    CFRunLoop::runInMode('appkit.tests.empty', 0.02, true);

    expect($seen)->toBe([]);

    CFRunLoop::runInMode('appkit.tests.observer', 0.02, false);

    expect($seen)->toBe([kCFRunLoopEntry, kCFRunLoopExit]);

    $loop->removeObserver($observer, 'appkit.tests.observer');

    expect($loop->containsObserver($observer, 'appkit.tests.observer'))->toBeFalse();

    $observer->invalidate();
    $timer->invalidate();

    expect($observer->isValid())->toBeFalse();
});

it('calls an observer that does not repeat once, then finds it invalid', function (): void {
    $calls = 0;
    $observer = CFRunLoopObserver::create(null, kCFRunLoopEntry, false, 0, function () use (&$calls): void {
        $calls++;
    });
    CFRunLoop::getMain()->addObserver($observer, 'appkit.tests.once');
    $timer = NSTimer::timerWithTimeIntervalTargetSelectorUserInfoRepeats(3600.0, new ObjCTarget(fn () => null), ObjCTarget::ACTION, null, false);
    NSRunLoop::mainRunLoop()->addTimerForMode($timer, 'appkit.tests.once');

    CFRunLoop::runInMode('appkit.tests.once', 0.02, false);
    CFRunLoop::runInMode('appkit.tests.once', 0.02, false);
    $timer->invalidate();

    expect($calls)->toBe(1)
        ->and($observer->doesRepeat())->toBeFalse()
        ->and($observer->isValid())->toBeFalse();
});

it('names the run loop activities as Core Foundation does', function (): void {
    expect([kCFRunLoopEntry, kCFRunLoopBeforeTimers, kCFRunLoopBeforeSources, kCFRunLoopBeforeWaiting, kCFRunLoopAfterWaiting, kCFRunLoopExit])
        ->toBe([1, 2, 4, 32, 64, 128])
        ->and(kCFRunLoopAllActivities)->toBe(0x0FFFFFFF);
});

it('rejects an observer callout that is not callable', function (): void {
    expect(fn () => CFRunLoopObserver::create(null, kCFRunLoopEntry, true, 0, 'no_such_function'))->toThrow(TypeError::class);
});

it('rejects a callout that is not callable', function (): void {
    [$read] = stream_socket_pair(STREAM_PF_UNIX, STREAM_SOCK_STREAM, 0);

    expect(fn () => CFFileDescriptor::create(null, streamDescriptor($read), false, 'no_such_function'))->toThrow(TypeError::class);
});
