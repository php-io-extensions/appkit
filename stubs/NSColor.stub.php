<?php

/** @generate-class-entries */

/**
 * @not-serializable
 */
class NSColor extends NSObject
{
    public static function colorWithRedGreenBlueAlpha(float $red, float $green, float $blue, float $alpha): NSColor {}

    /** +controlAccentColor: a catalog colour; convert it (colorUsingColorSpace:) before reading components. */
    public static function controlAccentColor(): NSColor {}

    /** +linkColor: a catalog colour, as controlAccentColor is. */
    public static function linkColor(): NSColor {}

    /** +separatorColor: a catalog colour, as controlAccentColor is. */
    public static function separatorColor(): NSColor {}

    /** +gridColor: a catalog colour, as controlAccentColor is. */
    public static function gridColor(): NSColor {}

    public function redComponent(): float {}

    public function greenComponent(): float {}

    public function blueComponent(): float {}

    public function alphaComponent(): float {}

    public function CGColor(): CGColor {}

    public static function colorWithCGColor(CGColor $cgColor): ?NSColor {}

    public function colorUsingColorSpace(NSColorSpace $space): ?NSColor {}
}

/**
 * @not-serializable
 */
class NSColorSpace extends NSObject
{
    /** initWithCGColorSpace:; null when AppKit takes none. */
    public static function initWithCGColorSpace(CGColorSpace $space): ?NSColorSpace {}

    public static function sRGBColorSpace(): NSColorSpace {}

    public static function displayP3ColorSpace(): NSColorSpace {}

    public function localizedName(): ?string {}

    /** CGColorSpace: the Core Graphics colour space AppKit's one is backed by; null when it has none. */
    public function CGColorSpace(): ?CGColorSpace {}
}
