<?php

/** @generate-class-entries */

/**
 * NSGestureRecognizer.h. NSGestureRecognizerStateRecognized is not a case: it is
 * NSGestureRecognizerStateEnded's other name (3), and a PHP enum holds a value once.
 */
enum NSGestureRecognizerState: int
{
    case POSSIBLE = 0;
    case BEGAN = 1;
    case CHANGED = 2;
    case ENDED = 3;
    case CANCELLED = 4;
    case FAILED = 5;
}

/**
 * Recognizes a gesture in the events its view receives and sends its action to its target.
 * AppKit does not retain the target: keep it (an ObjCTarget) for as long as the recognizer
 * may fire, as for a control's target.
 *
 * @not-serializable
 */
class NSGestureRecognizer extends NSObject
{
    /** [[<called class> alloc] initWithTarget:action:]: NSClickGestureRecognizer::initWithTargetAction() makes a click recognizer. $action is a selector name such as ObjCTarget::ACTION. */
    public static function initWithTargetAction(?NSObject $target, ?string $action): static {}

    public function isEnabled(): bool {}

    public function setEnabled(bool $enabled): void {}

    public function state(): NSGestureRecognizerState {}

    /**
     * Whether a left press goes to the view under it only once this recognizer has failed. The header says
     * NO by default; a new NSClickGestureRecognizer answers YES (measured, macOS 15), so a click on a button
     * inside the recognizer's view goes to the recognizer, and the button's action does not fire.
     */
    public function delaysPrimaryMouseButtonEvents(): bool {}

    public function setDelaysPrimaryMouseButtonEvents(bool $delaysPrimaryMouseButtonEvents): void {}

    /** The gesture's location in $view's coordinates; the window's base coordinates for null. */
    public function locationInView(?NSView $view): NSPoint {}

    /** The view it is attached to; null until addGestureRecognizer(). */
    public function view(): ?NSView {}
}

/**
 * @not-serializable
 */
class NSClickGestureRecognizer extends NSGestureRecognizer
{
    /** Bit 0 the left button, bit 1 the right, higher bits the others; 0x1 by default. */
    public function buttonMask(): int {}

    public function setButtonMask(int $buttonMask): void {}

    /** 1 by default. */
    public function numberOfClicksRequired(): int {}

    public function setNumberOfClicksRequired(int $numberOfClicksRequired): void {}
}
