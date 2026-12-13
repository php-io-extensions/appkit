<?php

/** @generate-class-entries */

/**
 * @var string
 * @cvalue appkit_cfstring_constant(kCGColorSpaceSRGB)
 */
const kCGColorSpaceSRGB = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaNone
 */
const kCGImageAlphaNone = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaPremultipliedLast
 */
const kCGImageAlphaPremultipliedLast = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaPremultipliedFirst
 */
const kCGImageAlphaPremultipliedFirst = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaLast
 */
const kCGImageAlphaLast = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaFirst
 */
const kCGImageAlphaFirst = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaNoneSkipLast
 */
const kCGImageAlphaNoneSkipLast = UNKNOWN;

/**
 * @var int
 * @cvalue kCGImageAlphaNoneSkipFirst
 */
const kCGImageAlphaNoneSkipFirst = UNKNOWN;

/**
 * @var int
 * @cvalue kCGBitmapByteOrderDefault
 */
const kCGBitmapByteOrderDefault = UNKNOWN;

/**
 * @var int
 * @cvalue kCGBitmapByteOrder32Little
 */
const kCGBitmapByteOrder32Little = UNKNOWN;

/**
 * @var int
 * @cvalue kCGBitmapByteOrder32Big
 */
const kCGBitmapByteOrder32Big = UNKNOWN;

/**
 * @var int
 * @cvalue kCGRenderingIntentDefault
 */
const kCGRenderingIntentDefault = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorSuccess
 */
const kCGErrorSuccess = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorFailure
 */
const kCGErrorFailure = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorIllegalArgument
 */
const kCGErrorIllegalArgument = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorInvalidConnection
 */
const kCGErrorInvalidConnection = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorInvalidContext
 */
const kCGErrorInvalidContext = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorCannotComplete
 */
const kCGErrorCannotComplete = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorNotImplemented
 */
const kCGErrorNotImplemented = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorRangeCheck
 */
const kCGErrorRangeCheck = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorTypeCheck
 */
const kCGErrorTypeCheck = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorInvalidOperation
 */
const kCGErrorInvalidOperation = UNKNOWN;

/**
 * @var int
 * @cvalue kCGErrorNoneAvailable
 */
const kCGErrorNoneAvailable = UNKNOWN;

enum CGInterpolationQuality: int
{
    case DEFAULT = 0;
    case NONE = 1;
    case LOW = 2;
    case HIGH = 3;
    case MEDIUM = 4;
}

enum CGBlendMode: int
{
    case NORMAL = 0;
    case MULTIPLY = 1;
    case SCREEN = 2;
    case OVERLAY = 3;
    case DARKEN = 4;
    case LIGHTEN = 5;
    case COLOR_DODGE = 6;
    case COLOR_BURN = 7;
    case SOFT_LIGHT = 8;
    case HARD_LIGHT = 9;
    case DIFFERENCE = 10;
    case EXCLUSION = 11;
    case HUE = 12;
    case SATURATION = 13;
    case COLOR = 14;
    case LUMINOSITY = 15;
    case CLEAR = 16;
    case COPY = 17;
    case SOURCE_IN = 18;
    case SOURCE_OUT = 19;
    case SOURCE_ATOP = 20;
    case DESTINATION_OVER = 21;
    case DESTINATION_IN = 22;
    case DESTINATION_OUT = 23;
    case DESTINATION_ATOP = 24;
    case XOR = 25;
    case PLUS_DARKER = 26;
    case PLUS_LIGHTER = 27;
}

/**
 * @not-serializable
 */
final class CFData extends CFType
{
    /**
     * CFDataCreate: a copy of $length bytes from the string $bytes, or read at the address $bytes
     * (an ext-fb buffer's pointer()). An address is trusted: it must hold $length readable bytes.
     * null when Core Foundation makes no data.
     */
    public static function create(?CFAllocator $allocator, string|int $bytes, int $length): ?CFData {}

    /**
     * CFDataCreateMutable: a mutable data of length 0. $capacity 0 lets it grow as its length is set;
     * above 0 is the most bytes it may hold. null when Core Foundation makes no data.
     */
    public static function createMutable(?CFAllocator $allocator, int $capacity): ?CFData {}

    public function getLength(): int {}

    /**
     * CFDataGetMutableBytePtr: the address of a mutable data's bytes, or 0 when that pointer is NULL.
     * It holds getLength() bytes until the length is set again or the data is released.
     */
    public function getMutableBytePtr(): int {}

    /**
     * CFDataGetBytes: the $range of the data's bytes, copied into $buffer. Core Foundation reads the
     * range as given: it must lie within getLength().
     */
    public function getBytes(CFRange $range, ?string &$buffer): void {}

    /** CFDataSetLength: a mutable data's length. New bytes are zero. */
    public function setLength(int $length): void {}
}

/** CFRange: a run of $length items from $location. */
final class CFRange
{
    public int $location;

    public int $length;

    public function __construct(int $location, int $length) {}
}

/**
 * @not-serializable
 */
final class CGDataProvider extends CFType
{
    /** null when Core Graphics refuses the data: an empty CFData */
    public static function createWithCFData(CFData $data): ?CGDataProvider {}

    /**
     * CGDataProviderCreateDirect over $size bytes at $address: Core Graphics reads the memory in
     * place, never copying it or freeing it. The memory (an ext-fb buffer's pointer()) is the
     * caller's and must outlive every image made from the provider. An address is trusted.
     * null when Core Graphics makes no provider (a size below 1).
     */
    public static function createDirect(int $address, int $size): ?CGDataProvider {}
}

/**
 * @not-serializable
 */
final class CGColorSpace extends CFType
{
    /** null when no colour space has that name (a kCGColorSpace* string) */
    public static function createWithName(string $name): ?CGColorSpace {}

    /** CGColorSpaceCopyICCData: the space's ICC profile; null when it has none. */
    public function copyICCData(): ?CFData {}
}

/**
 * A CGColorRef.
 *
 * @not-serializable
 */
final class CGColor extends CFType
{
}

/**
 * @not-serializable
 */
final class CGImage extends CFType
{
    /**
     * CGImageCreate. $bitmapInfo is a kCGImageAlpha* value, or'ed with a kCGBitmapByteOrder* one.
     * $decode is null or a list of floats, two per colour component of $space. null when Core
     * Graphics refuses the description, a provider shorter than it included.
     */
    public static function create(int $width, int $height, int $bitsPerComponent, int $bitsPerPixel, int $bytesPerRow, ?CGColorSpace $space, int $bitmapInfo, ?CGDataProvider $provider, ?array $decode, bool $shouldInterpolate, int $intent): ?CGImage {}

    public function getWidth(): int {}

    public function getHeight(): int {}

    /** CGImageCreateWithImageInRect: the part of $image inside $rect, in pixels; null when they do not meet. */
    public static function createWithImageInRect(CGImage $image, NSRect $rect): ?CGImage {}
}

/**
 * @var int
 * @cvalue kCGGradientDrawsBeforeStartLocation
 */
const kCGGradientDrawsBeforeStartLocation = UNKNOWN;

/**
 * @var int
 * @cvalue kCGGradientDrawsAfterEndLocation
 */
const kCGGradientDrawsAfterEndLocation = UNKNOWN;

enum CGLineCap: int
{
    case BUTT = 0;
    case ROUND = 1;
    case SQUARE = 2;
}

enum CGLineJoin: int
{
    case MITER = 0;
    case ROUND = 1;
    case BEVEL = 2;
}

final class CGAffineTransform
{
    public float $a;
    public float $b;
    public float $c;
    public float $d;
    public float $tx;
    public float $ty;

    public function __construct(float $a, float $b, float $c, float $d, float $tx, float $ty) {}
}

/**
 * @not-serializable
 */
final class CGPath extends CFType
{
    public static function createMutable(): ?CGPath {}

    public function moveToPoint(?CGAffineTransform $m, float $x, float $y): void {}

    public function addLineToPoint(?CGAffineTransform $m, float $x, float $y): void {}

    public function addCurveToPoint(?CGAffineTransform $m, float $cp1x, float $cp1y, float $cp2x, float $cp2y, float $x, float $y): void {}

    public function closeSubpath(): void {}
}

/**
 * @not-serializable
 */
final class CGGradient extends CFType
{
    public static function createWithColorComponents(?CGColorSpace $space, array $components, ?array $locations, int $count): ?CGGradient {}
}

/**
 * @not-serializable
 */
final class CGFont extends CFType
{
    public static function createWithDataProvider(CGDataProvider $provider): ?CGFont {}
}

/**
 * @not-serializable
 */
final class CTFont extends CFType
{
    public static function createWithGraphicsFont(CGFont $graphicsFont, float $size, ?CGAffineTransform $matrix, ?CFType $attributes): ?CTFont {}

    public function drawGlyphs(int $glyphs, int $positions, int $count, CGContext $context): void {}
}

function vDSP_vfltu16(int $A, int $IA, int $C, int $IC, int $N): void {}

function vDSP_vfixu16(int $A, int $IA, int $C, int $IC, int $N): void {}

function vDSP_mmovD(int $A, int $C, int $M, int $N, int $TA, int $TC): void {}

/**
 * A CGContextRef: the one NSGraphicsContext::currentContext()->CGContext() answers inside drawRect:.
 *
 * @not-serializable
 */
class CGContext extends CFType
{
    public function setBlendMode(CGBlendMode $mode): void {}

    public function saveGState(): void {}

    public function restoreGState(): void {}

    public function clipToRect(NSRect $rect): void {}

    public function clipToRects(array $rects, int $count): void {}

    public function clip(): void {}

    public function eoClip(): void {}

    public function clipToMask(NSRect $rect, CGImage $mask): void {}

    public function translateCTM(float $tx, float $ty): void {}

    public function scaleCTM(float $sx, float $sy): void {}

    public function concatCTM(CGAffineTransform $transform): void {}

    public function setAlpha(float $alpha): void {}

    public function setInterpolationQuality(CGInterpolationQuality $quality): void {}

    public function getInterpolationQuality(): CGInterpolationQuality {}

    /** CGContextDrawImage: $image scaled into $rect, in the context's user space. */
    public function drawImage(NSRect $rect, CGImage $image): void {}

    public function drawTiledImage(NSRect $rect, CGImage $image): void {}

    /** CGContextSetRGBFillColor: the fill color, in the generic RGB space, each component 0 to 1. */
    public function setRGBFillColor(float $red, float $green, float $blue, float $alpha): void {}

    public function setRGBStrokeColor(float $red, float $green, float $blue, float $alpha): void {}

    public function setLineWidth(float $width): void {}

    public function setLineCap(CGLineCap $cap): void {}

    public function setLineJoin(CGLineJoin $join): void {}

    public function setMiterLimit(float $limit): void {}

    public function setLineDash(float $phase, array $lengths, int $count): void {}

    public function addPath(CGPath $path): void {}

    public function fillPath(): void {}

    public function eoFillPath(): void {}

    public function strokePath(): void {}

    public function replacePathWithStrokedPath(): void {}

    /** CGContextFillRect: $rect painted with the fill color, in the context's user space. */
    public function fillRect(NSRect $rect): void {}

    public function clearRect(NSRect $rect): void {}

    public function flush(): void {}

    public function drawLinearGradient(CGGradient $gradient, NSPoint $startPoint, NSPoint $endPoint, int $options): void {}

    public function drawRadialGradient(CGGradient $gradient, NSPoint $startCenter, float $startRadius, NSPoint $endCenter, float $endRadius, int $options): void {}

    public function beginTransparencyLayer(?CFType $auxiliaryInfo): void {}

    public function endTransparencyLayer(): void {}
}

/**
 * A CGContextRef made by CGBitmapContextCreate: drawing lands in memory.
 *
 * @not-serializable
 */
final class CGBitmapContext extends CGContext
{
    /**
     * CGBitmapContextCreate over the memory at $data (an address; 0 lets Core Graphics allocate). The memory is
     * trusted, as every address hand-off is, and must outlive the context. null when Core Graphics makes none.
     */
    public static function create(int $data, int $width, int $height, int $bitsPerComponent, int $bytesPerRow, ?CGColorSpace $space, int $bitmapInfo): ?CGBitmapContext {}

    /** CGBitmapContextGetData: the address of the context's memory, the caller's or the one Core Graphics allocated; 0 when it has none. */
    public function getData(): int {}

    public function createImage(): ?CGImage {}
}
