<?php

declare(strict_types=1);

it('measures intervals from now', function (): void {
    // Each date lies between the readings taken around it, however long the calls take.
    $before = NSDate::date()->timeIntervalSince1970();
    $later = NSDate::dateWithTimeIntervalSinceNow(10.0);
    $left = $later->timeIntervalSinceNow();
    $after = NSDate::date()->timeIntervalSince1970();

    expect($later->timeIntervalSince1970() - 10.0)->toBeGreaterThanOrEqual($before - 0.001)->toBeLessThanOrEqual($after + 0.001)
        ->and($left)->toBeLessThanOrEqual(10.0)->toBeGreaterThanOrEqual(10.0 - ($after - $before) - 0.001)
        ->and(NSDate::distantPast()->timeIntervalSinceNow())->toBeLessThan(0.0)
        ->and(NSDate::distantFuture()->timeIntervalSinceNow())->toBeGreaterThan(0.0);
});

it('compares by value through isEqual', function (): void {
    expect(NSDate::distantFuture()->isEqual(NSDate::distantFuture()))->toBeTrue()
        ->and(NSDate::distantFuture()->isEqual(NSDate::distantPast()))->toBeFalse()
        ->and(NSDate::distantFuture()->isEqual(null))->toBeFalse();
});
