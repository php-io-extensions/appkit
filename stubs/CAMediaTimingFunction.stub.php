<?php

/** @generate-class-entries */

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionLinear)
 */
const kCAMediaTimingFunctionLinear = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseIn)
 */
const kCAMediaTimingFunctionEaseIn = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseOut)
 */
const kCAMediaTimingFunctionEaseOut = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionEaseInEaseOut)
 */
const kCAMediaTimingFunctionEaseInEaseOut = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) kCAMediaTimingFunctionDefault)
 */
const kCAMediaTimingFunctionDefault = UNKNOWN;

/**
 * The pace of an animation: a cubic Bézier from (0, 0) to (1, 1).
 *
 * @not-serializable
 */
class CAMediaTimingFunction extends NSObject
{
    /** $name is one of the kCAMediaTimingFunction* constants; Core Animation raises for any other (AppKitException, CAMediaTimingFunctionInvalid). */
    public static function functionWithName(string $name): static {}

    /** +functionWithControlPoints::::, the two inner control points of the curve. */
    public static function functionWithControlPoints(float $c1x, float $c1y, float $c2x, float $c2y): static {}
}
