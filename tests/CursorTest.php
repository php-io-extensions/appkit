<?php

declare(strict_types=1);

/*
 * The system cursors as AppKit hands them out, and the application's cursor
 * stack: set replaces the current cursor, push and pop stack one on top.
 */

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
});

it('hands out each system cursor as an NSCursor, the same object again', function (): void {
    $cursors = [
        NSCursor::arrowCursor(),
        NSCursor::IBeamCursor(),
        NSCursor::pointingHandCursor(),
        NSCursor::crosshairCursor(),
        NSCursor::openHandCursor(),
        NSCursor::closedHandCursor(),
        NSCursor::operationNotAllowedCursor(),
        NSCursor::resizeLeftRightCursor(),
        NSCursor::resizeUpDownCursor(),
        NSCursor::currentCursor(),
    ];

    foreach ($cursors as $cursor) {
        expect($cursor)->toBeInstanceOf(NSCursor::class);
    }
    expect(NSCursor::arrowCursor())->toBe($cursors[0])
        ->and($cursors[1])->not->toBe($cursors[0]);
});

it('makes the frame resize cursors for an edge or a corner', function (): void {
    $corner = NSCursor::frameResizeCursorFromPositionInDirections(NSCursorFrameResizePosition::TOP_LEFT, NSCursorFrameResizeDirections::ALL);
    $edge = NSCursor::frameResizeCursorFromPositionInDirections(NSCursorFrameResizePosition::RIGHT, NSCursorFrameResizeDirections::OUTWARD);
    $inward = NSCursor::frameResizeCursorFromPositionInDirections(
        NSCursorFrameResizePosition::BOTTOM_RIGHT,
        NSCursorFrameResizeDirections::INWARD->value,
    );

    expect($corner)->toBeInstanceOf(NSCursor::class)
        ->and($edge)->toBeInstanceOf(NSCursor::class)
        ->and($inward)->toBeInstanceOf(NSCursor::class);
});

it('sets the current cursor, pushes one on top and pops back to it', function (): void {
    $arrow = NSCursor::arrowCursor();
    $beam = NSCursor::IBeamCursor();

    $arrow->set();
    expect(NSCursor::currentCursor())->toBe($arrow);

    $beam->push();
    expect(NSCursor::currentCursor())->toBe($beam);

    NSCursor::pop();
    expect(NSCursor::currentCursor())->toBe($arrow);
});
