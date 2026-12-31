<?php

declare(strict_types=1);

/** A vertical scroller, 16 by 220, its top at window y 240: flipped, its own y runs down from there. */
function verticalScroller(NSWindow $window, float $value): NSScroller
{
    $scroller = NSScroller::initWithFrame(new NSRect(160.0, 20.0, 16.0, 220.0));
    $scroller->setScrollerStyle(NSScrollerStyle::LEGACY);
    $scroller->setEnabled(true);
    $scroller->setKnobProportion(0.2);
    $scroller->setDoubleValue($value);
    $window->contentView()->addSubview($scroller);

    return $scroller;
}

/**
 * A press and release at $at, handed to AppKit in the call: a scroller tracks the press until it reads the
 * release, which waits at the head of the queue, so it has acted when sendEvent() returns.
 */
function pressScroller(NSWindow $window, NSPoint $at): void
{
    $app = NSApplication::sharedApplication();
    $event = static fn (NSEventType $type, float $pressure): NSEvent => NSEvent::mouseEventWithTypeLocationModifierFlagsTimestampWindowNumberContextEventNumberClickCountPressure(
        $type, $at, 0, 0.0, $window->windowNumber(), null, 0, 1, $pressure,
    );
    $app->postEventAtStart($event(NSEventType::LEFT_MOUSE_UP, 0.0), true);
    $app->sendEvent($event(NSEventType::LEFT_MOUSE_DOWN, 1.0));
}

it('tells PHP which page part was pressed, through its own target and action, and leaves the value', function (): void {
    $window = newWindow(200, 260);
    $scroller = verticalScroller($window, 0.0);
    $received = [];
    $target = new ObjCTarget(function (?NSObject $sender) use (&$received, $scroller): void {
        $received[] = [$sender, $scroller->hitPart()];
    });
    $scroller->setTarget($target);
    $scroller->setAction(ObjCTarget::ACTION);
    $window->makeKeyAndOrderFront(null);

    expect($scroller->hitPart())->toBe(NSScrollerPart::NO_PART);

    // The knob is at the top: a press near the bottom of the track pages down.
    pressScroller($window, new NSPoint(168.0, 25.0));
    $afterDown = $scroller->doubleValue();

    // The knob is at the bottom: a press near the top pages up.
    $scroller->setDoubleValue(1.0);
    pressScroller($window, new NSPoint(168.0, 235.0));

    expect($received)->toBe([[$scroller, NSScrollerPart::INCREMENT_PAGE], [$scroller, NSScrollerPart::DECREMENT_PAGE]])
        ->and($afterDown)->toBe(0.0)
        ->and($scroller->doubleValue())->toBe(1.0);

    $scroller->setTarget(null);
    pressScroller($window, new NSPoint(168.0, 235.0));

    expect($received)->toHaveCount(2);
    $window->close();
});

it('places the knob in its slot by the value, and names the part at a window point', function (): void {
    $window = newWindow(200, 260);
    $scroller = verticalScroller($window, 0.5);
    $knob = $scroller->rectForPart(NSScrollerPart::KNOB);
    $slot = $scroller->rectForPart(NSScrollerPart::KNOB_SLOT);
    $at = static fn (float $y): NSPoint => new NSPoint(168.0, 240.0 - $y);

    // Half way, the knob's middle is the slot's.
    expect($slot->height)->toBeGreaterThan($knob->height)
        ->and($knob->height)->toBeGreaterThan(0.0)
        ->and($knob->y + $knob->height / 2)->toEqualWithDelta($slot->y + $slot->height / 2, 1.0)
        ->and($scroller->testPart($at($knob->y + $knob->height / 2)))->toBe(NSScrollerPart::KNOB)
        ->and($scroller->testPart($at($knob->y - 10.0)))->toBe(NSScrollerPart::DECREMENT_PAGE)
        ->and($scroller->testPart($at($knob->y + $knob->height + 10.0)))->toBe(NSScrollerPart::INCREMENT_PAGE)
        ->and($scroller->testPart(new NSPoint(20.0, 100.0)))->toBe(NSScrollerPart::NO_PART);

    $scroller->setDoubleValue(1.0);

    expect($scroller->rectForPart(NSScrollerPart::KNOB)->y)->toBeGreaterThan($knob->y);
});

it('makes the knob as long as its proportion of the slot', function (): void {
    $scroller = verticalScroller(newWindow(200, 260), 0.0);
    $short = $scroller->rectForPart(NSScrollerPart::KNOB)->height;
    $scroller->setKnobProportion(0.8);

    expect($scroller->knobProportion())->toEqualWithDelta(0.8, 0.0001)
        ->and($scroller->rectForPart(NSScrollerPart::KNOB)->height)->toBeGreaterThan($short);
});

it('keeps the style it is given, and gives a width for a size and a style', function (): void {
    $scroller = NSScroller::initWithFrame(new NSRect(0.0, 0.0, 16.0, 220.0));
    $scroller->setScrollerStyle(NSScrollerStyle::OVERLAY);
    $overlay = $scroller->scrollerStyle();
    $scroller->setScrollerStyle(NSScrollerStyle::LEGACY);
    $width = NSScroller::scrollerWidthForControlSizeScrollerStyle(...);

    expect([$overlay, $scroller->scrollerStyle()])->toBe([NSScrollerStyle::OVERLAY, NSScrollerStyle::LEGACY])
        ->and($width(NSControlSize::REGULAR, NSScrollerStyle::LEGACY))->toBeGreaterThan($width(NSControlSize::SMALL, NSScrollerStyle::LEGACY))
        ->and(NSScroller::preferredScrollerStyle())->toBeInstanceOf(NSScrollerStyle::class)
        ->and(NSPreferredScrollerStyleDidChangeNotification)->toBe('NSPreferredScrollerStyleDidChangeNotification');
});