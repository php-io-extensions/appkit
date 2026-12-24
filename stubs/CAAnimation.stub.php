<?php

/** @generate-class-entries */

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAFillModeForwards)
 */
const kCAFillModeForwards = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAFillModeBackwards)
 */
const kCAFillModeBackwards = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAFillModeBoth)
 */
const kCAFillModeBoth = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAFillModeRemoved)
 */
const kCAFillModeRemoved = UNKNOWN;

/**
 * An animation a layer runs: its timing. A layer copies the animation it is given, so a change
 * made to it afterwards does not reach the copy that runs.
 *
 * @not-serializable
 */
class CAAnimation extends NSObject
{
    /** +animation, of the class it is called on. */
    public static function animation(): static {}

    /** Seconds; 0 is Core Animation's default, a quarter of a second. */
    public function duration(): float {}

    public function setDuration(float $duration): void {}

    /** Seconds on the layer's own clock; 0 starts the animation as it is added. */
    public function beginTime(): float {}

    public function setBeginTime(float $beginTime): void {}

    public function timingFunction(): ?CAMediaTimingFunction {}

    public function setTimingFunction(?CAMediaTimingFunction $timingFunction): void {}

    /** One of the kCAFillMode* constants. */
    public function fillMode(): string {}

    public function setFillMode(string $fillMode): void {}

    public function isRemovedOnCompletion(): bool {}

    public function setRemovedOnCompletion(bool $removedOnCompletion): void {}
}

/**
 * An animation of one of a layer's properties, named by key path: "opacity",
 * "transform.translation.x", "bounds.size.height".
 *
 * @not-serializable
 */
class CAPropertyAnimation extends CAAnimation
{
    /** +animationWithKeyPath:, of the class it is called on. */
    public static function animationWithKeyPath(?string $path): static {}

    public function keyPath(): ?string {}

    public function setKeyPath(?string $keyPath): void {}

    /** Whether the animated value is added to the property's own, not put in its place. */
    public function isAdditive(): bool {}

    public function setAdditive(bool $additive): void {}
}

/**
 * A property animation between values of its own: from, to and by, each an NSNumber for a
 * number property, or null to leave it to Core Animation. It needs no drawn state to start from.
 *
 * @not-serializable
 */
class CABasicAnimation extends CAPropertyAnimation
{
    public function fromValue(): ?NSObject {}

    public function setFromValue(?NSObject $fromValue): void {}

    public function toValue(): ?NSObject {}

    public function setToValue(?NSObject $toValue): void {}

    public function byValue(): ?NSObject {}

    public function setByValue(?NSObject $byValue): void {}
}
