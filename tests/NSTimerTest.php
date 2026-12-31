<?php

declare(strict_types=1);

/** Runs the loop until $until() holds: no clock ends the wait. */
function runLoopUntil(callable $until): void
{
    while (! $until()) {
        CFRunLoop::runInMode(kCFRunLoopDefaultMode, 0.05, false);
    }
}

/** Runs the loop until a timer made now has fired: every timer due before it has had its turn. */
function runLoopPastATimer(): void
{
    $fired = false;
    $target = new ObjCTarget(function () use (&$fired): void {
        $fired = true;
    });
    NSTimer::scheduledTimerWithTimeIntervalTargetSelectorUserInfoRepeats(0.05, $target, ObjCTarget::ACTION, null, false);
    runLoopUntil(function () use (&$fired): bool { return $fired; });
}

it('fires a repeating timer into PHP while the run loop runs, and stops once it is invalidated', function (): void {
    $fired = [];
    $target = new ObjCTarget(function (?NSObject $timer) use (&$fired): void {
        $fired[] = $timer;
    });
    $timer = NSTimer::scheduledTimerWithTimeIntervalTargetSelectorUserInfoRepeats(0.02, $target, ObjCTarget::ACTION, null, true);

    expect($timer->isValid())->toBeTrue();
    runLoopUntil(function () use (&$fired): bool { return count($fired) >= 3; });
    $timer->invalidate();
    $count = count($fired);
    runLoopPastATimer();

    expect($count)->toBeGreaterThanOrEqual(3)
        ->and($fired[0])->toBeInstanceOf(NSTimer::class)
        ->and($timer->isValid())->toBeFalse()
        ->and(count($fired))->toBe($count);
});

it('fires a one-shot timer once and then it is no longer valid', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    $timer = NSTimer::scheduledTimerWithTimeIntervalTargetSelectorUserInfoRepeats(0.02, $target, ObjCTarget::ACTION, null, false);

    runLoopUntil(function () use (&$hits): bool { return $hits > 0; });
    runLoopPastATimer();

    expect($hits)->toBe(1)->and($timer->isValid())->toBeFalse();
});

it('fires a timer made apart and given to the run loop in the common modes', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    $timer = NSTimer::timerWithTimeIntervalTargetSelectorUserInfoRepeats(0.02, $target, ObjCTarget::ACTION, null, false);
    runLoopPastATimer();

    expect($hits)->toBe(0);
    NSRunLoop::currentRunLoop()->addTimerForMode($timer, NSRunLoopCommonModes);
    runLoopUntil(function () use (&$hits): bool { return $hits > 0; });

    expect($hits)->toBe(1);
});

it('fires at the fire date it is moved to', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    // Due an hour from now, then moved to 0.05 seconds from now.
    $timer = NSTimer::timerWithTimeIntervalTargetSelectorUserInfoRepeats(3600.0, $target, ObjCTarget::ACTION, null, true);
    NSRunLoop::currentRunLoop()->addTimerForMode($timer, NSRunLoopCommonModes);

    $due = NSDate::dateWithTimeIntervalSinceNow(0.05);

    expect($timer->fireDate()->timeIntervalSince1970())->toBeGreaterThan($due->timeIntervalSince1970());

    $timer->setFireDate($due);

    expect($timer->fireDate()->timeIntervalSince1970())->toEqualWithDelta($due->timeIntervalSince1970(), 0.001);

    runLoopUntil(function () use (&$hits): bool { return $hits > 0; });

    expect($hits)->toBe(1);

    $timer->invalidate();
});

it('has no modal window outside a modal session', function (): void {
    expect(NSApplication::sharedApplication()->modalWindow())->toBeNull();
});
