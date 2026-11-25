<?php

/** @generate-class-entries */

enum CACornerMask: int
{
    case MIN_X_MIN_Y_CORNER = 1;
    case MAX_X_MIN_Y_CORNER = 2;
    case MIN_X_MAX_Y_CORNER = 4;
    case MAX_X_MAX_Y_CORNER = 8;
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

    public function backgroundColor(): ?CGColor {}

    public function setBackgroundColor(?CGColor $backgroundColor): void {}

    public function borderWidth(): float {}

    public function setBorderWidth(float $borderWidth): void {}

    public function borderColor(): ?CGColor {}

    public function setBorderColor(?CGColor $borderColor): void {}

    public function opacity(): float {}

    /** A copy of the layer as it is drawn now, mid-animation values included; null before the layer is committed. */
    public function presentationLayer(): ?CALayer {}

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
