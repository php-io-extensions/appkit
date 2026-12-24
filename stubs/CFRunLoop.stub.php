<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue kCFRunLoopEntry
 */
const kCFRunLoopEntry = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopBeforeTimers
 */
const kCFRunLoopBeforeTimers = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopBeforeSources
 */
const kCFRunLoopBeforeSources = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopBeforeWaiting
 */
const kCFRunLoopBeforeWaiting = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopAfterWaiting
 */
const kCFRunLoopAfterWaiting = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopExit
 */
const kCFRunLoopExit = UNKNOWN;

/**
 * @var int
 * @cvalue kCFRunLoopAllActivities
 */
const kCFRunLoopAllActivities = UNKNOWN;

enum CFRunLoopRunResult: int
{
    case FINISHED = 1;
    case STOPPED = 2;
    case TIMED_OUT = 3;
    case HANDLED_SOURCE = 4;
}

/**
 * @not-serializable
 */
final class CFRunLoop extends CFType
{
    public static function getMain(): CFRunLoop {}

    public static function getCurrent(): CFRunLoop {}

    public static function run(): void {}

    public static function runInMode(string $mode, float $seconds, bool $returnAfterSourceHandled): CFRunLoopRunResult {}

    public function stop(): void {}

    public function wakeUp(): void {}

    public function isWaiting(): bool {}

    public function copyCurrentMode(): ?string {}

    public function addSource(CFRunLoopSource $source, string $mode): void {}

    public function removeSource(CFRunLoopSource $source, string $mode): void {}

    public function containsSource(CFRunLoopSource $source, string $mode): bool {}

    public function addObserver(CFRunLoopObserver $observer, string $mode): void {}

    public function removeObserver(CFRunLoopObserver $observer, string $mode): void {}

    public function containsObserver(CFRunLoopObserver $observer, string $mode): bool {}
}

/**
 * @not-serializable
 */
final class CFRunLoopObserver extends CFType
{
    /**
     * @param int $activities the kCFRunLoop… activities to be called at, combined
     * @param callable $callout called as $callout(CFRunLoopObserver $observer, int $activity)
     */
    public static function create(?CFAllocator $allocator, int $activities, bool $repeats, int $order, callable $callout): ?CFRunLoopObserver {}

    public function getActivities(): int {}

    public function doesRepeat(): bool {}

    public function getOrder(): int {}

    public function invalidate(): void {}

    public function isValid(): bool {}
}

/**
 * @not-serializable
 */
final class CFRunLoopSource extends CFType
{
    public function getOrder(): int {}

    public function invalidate(): void {}

    public function isValid(): bool {}

    public function signal(): void {}
}
