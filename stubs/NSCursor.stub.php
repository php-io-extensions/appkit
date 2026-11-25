<?php

/** @generate-class-entries */

/** NS_CLOSED_ENUM (macOS 15): an edge, or two edges ORed into a corner. */
enum NSCursorFrameResizePosition: int
{
    case TOP = 1;
    case LEFT = 2;
    case BOTTOM = 4;
    case RIGHT = 8;
    case TOP_LEFT = 3;
    case TOP_RIGHT = 9;
    case BOTTOM_LEFT = 6;
    case BOTTOM_RIGHT = 12;
}

/** NS_OPTIONS (macOS 15): combine the values with |. */
enum NSCursorFrameResizeDirections: int
{
    case INWARD = 1;
    case OUTWARD = 2;
    case ALL = 3;
}

/**
 * @not-serializable
 */
class NSCursor extends NSObject
{
    public static function currentCursor(): NSCursor {}

    public static function arrowCursor(): NSCursor {}

    public static function IBeamCursor(): NSCursor {}

    public static function pointingHandCursor(): NSCursor {}

    public static function crosshairCursor(): NSCursor {}

    public static function openHandCursor(): NSCursor {}

    public static function closedHandCursor(): NSCursor {}

    public static function operationNotAllowedCursor(): NSCursor {}

    /** API_TO_BE_DEPRECATED in the macOS 15 SDK, in favour of frameResizeCursorFromPositionInDirections(). */
    public static function resizeLeftRightCursor(): NSCursor {}

    /** API_TO_BE_DEPRECATED in the macOS 15 SDK, in favour of frameResizeCursorFromPositionInDirections(). */
    public static function resizeUpDownCursor(): NSCursor {}

    /** macOS 15; older: the runtime's unrecognized-selector NSInvalidArgumentException. */
    public static function frameResizeCursorFromPositionInDirections(NSCursorFrameResizePosition $position, NSCursorFrameResizeDirections|int $directions): NSCursor {}

    public function set(): void {}

    public function push(): void {}

    /** +pop: the class method (PHP cannot also declare the instance -pop under the same name). */
    public static function pop(): void {}
}
