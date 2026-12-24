<?php

/** @generate-class-entries */

enum CACornerMask: int
{
    case MIN_X_MIN_Y_CORNER = 1;
    case MAX_X_MIN_Y_CORNER = 2;
    case MIN_X_MAX_Y_CORNER = 4;
    case MAX_X_MAX_Y_CORNER = 8;
}

enum CAAutoresizingMask: int
{
    case NOT_SIZABLE = 0;
    case MIN_X_MARGIN = 1;
    case WIDTH_SIZABLE = 2;
    case MAX_X_MARGIN = 4;
    case MIN_Y_MARGIN = 8;
    case HEIGHT_SIZABLE = 16;
    case MAX_Y_MARGIN = 32;
}

/**
 * Core Animation's transactions. begin() opens one on the current thread and commit() sends what
 * changed inside it to the render server. A change made outside one is put in an implicit
 * transaction, which Core Animation commits when the thread's run loop next turns.
 *
 * @not-serializable
 */
class CATransaction extends NSObject
{
    public static function begin(): void {}

    public static function commit(): void {}
}

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityCenter)
 */
const kCAGravityCenter = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityTop)
 */
const kCAGravityTop = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityBottom)
 */
const kCAGravityBottom = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityLeft)
 */
const kCAGravityLeft = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityRight)
 */
const kCAGravityRight = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityTopLeft)
 */
const kCAGravityTopLeft = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityTopRight)
 */
const kCAGravityTopRight = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityBottomLeft)
 */
const kCAGravityBottomLeft = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityBottomRight)
 */
const kCAGravityBottomRight = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityResize)
 */
const kCAGravityResize = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityResizeAspect)
 */
const kCAGravityResizeAspect = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAGravityResizeAspectFill)
 */
const kCAGravityResizeAspectFill = UNKNOWN;

/**
 * @not-serializable
 */
class CALayer extends NSObject
{
    /** [CALayer layer] */
    public static function layer(): CALayer {}

    public function contentsScale(): float {}

    public function setContentsScale(float $contentsScale): void {}

    /** @return list<CALayer> */
    public function sublayers(): array {}

    public function addSublayer(CALayer $layer): void {}

    public function removeFromSuperlayer(): void {}

    public function bounds(): NSRect {}

    public function frame(): NSRect {}

    public function setFrame(NSRect $frame): void {}

    /** CAAutoresizingMask bits. */
    public function autoresizingMask(): int {}

    public function setAutoresizingMask(CAAutoresizingMask|int $autoresizingMask): void {}

    public function backgroundColor(): ?CGColor {}

    public function setBackgroundColor(?CGColor $backgroundColor): void {}

    public function borderWidth(): float {}

    public function setBorderWidth(float $borderWidth): void {}

    public function borderColor(): ?CGColor {}

    public function setBorderColor(?CGColor $borderColor): void {}

    public function opacity(): float {}

    public function setOpacity(float $opacity): void {}

    /** A copy of the layer as it is drawn now, mid-animation values included; null before the layer is committed. */
    public function presentationLayer(): ?CALayer {}

    /** addAnimation:forKey: the layer runs a copy of $anim; an animation already under $key is replaced. */
    public function addAnimationForKey(CAAnimation $anim, ?string $key): void {}

    public function removeAnimationForKey(string $key): void {}

    public function removeAllAnimations(): void {}

    /** The copy of the animation the layer runs under $key; null when it runs none. */
    public function animationForKey(string $key): ?CAAnimation {}

    /** The keys of the animations the layer runs, as a list of strings; null when it runs none. */
    public function animationKeys(): ?array {}

    /** The contents object: a CGImageRef comes back as CGImage, any other object boxed as its class. */
    public function contents(): NSObject|CFType|null {}

    /** The contents object: an NSImage, a CGImage, or any object CALayer takes. */
    public function setContents(NSObject|CFType|null $contents): void {}

    /** A kCAGravity* string. */
    public function contentsGravity(): string {}

    public function setContentsGravity(string $contentsGravity): void {}

    public function masksToBounds(): bool {}

    public function setMasksToBounds(bool $masksToBounds): void {}

    public function cornerRadius(): float {}

    public function setCornerRadius(float $cornerRadius): void {}

    /** CACornerMask bits. */
    public function maskedCorners(): int {}

    public function setMaskedCorners(CACornerMask|int $maskedCorners): void {}
}
