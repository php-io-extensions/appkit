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

    /*
     * The system's catalog colours, each +<name> on NSColor. They follow the appearance, the accent
     * and the contrast setting: convert one (colorUsingColorSpace:) before reading components.
     */

    public static function labelColor(): NSColor {}

    public static function secondaryLabelColor(): NSColor {}

    public static function tertiaryLabelColor(): NSColor {}

    public static function quaternaryLabelColor(): NSColor {}

    public static function quinaryLabelColor(): NSColor {}

    public static function textColor(): NSColor {}

    public static function placeholderTextColor(): NSColor {}

    public static function selectedTextColor(): NSColor {}

    public static function textBackgroundColor(): NSColor {}

    public static function selectedTextBackgroundColor(): NSColor {}

    public static function unemphasizedSelectedTextBackgroundColor(): NSColor {}

    public static function unemphasizedSelectedTextColor(): NSColor {}

    /** macOS 14. */
    public static function textInsertionPointColor(): NSColor {}

    public static function headerTextColor(): NSColor {}

    public static function windowFrameTextColor(): NSColor {}

    public static function windowBackgroundColor(): NSColor {}

    public static function underPageBackgroundColor(): NSColor {}

    public static function controlBackgroundColor(): NSColor {}

    public static function controlColor(): NSColor {}

    public static function controlTextColor(): NSColor {}

    public static function disabledControlTextColor(): NSColor {}

    public static function selectedControlColor(): NSColor {}

    public static function selectedControlTextColor(): NSColor {}

    public static function alternateSelectedControlTextColor(): NSColor {}

    public static function selectedMenuItemTextColor(): NSColor {}

    public static function selectedContentBackgroundColor(): NSColor {}

    public static function unemphasizedSelectedContentBackgroundColor(): NSColor {}

    public static function keyboardFocusIndicatorColor(): NSColor {}

    public static function findHighlightColor(): NSColor {}

    public static function highlightColor(): NSColor {}

    public static function shadowColor(): NSColor {}

    public static function scrubberTexturedBackgroundColor(): NSColor {}

    /** macOS 14. */
    public static function systemFillColor(): NSColor {}

    /** macOS 14. */
    public static function secondarySystemFillColor(): NSColor {}

    /** macOS 14. */
    public static function tertiarySystemFillColor(): NSColor {}

    /** macOS 14. */
    public static function quaternarySystemFillColor(): NSColor {}

    /** macOS 14. */
    public static function quinarySystemFillColor(): NSColor {}

    public static function systemRedColor(): NSColor {}

    public static function systemGreenColor(): NSColor {}

    public static function systemBlueColor(): NSColor {}

    public static function systemOrangeColor(): NSColor {}

    public static function systemYellowColor(): NSColor {}

    public static function systemBrownColor(): NSColor {}

    public static function systemPinkColor(): NSColor {}

    public static function systemPurpleColor(): NSColor {}

    public static function systemGrayColor(): NSColor {}

    public static function systemTealColor(): NSColor {}

    public static function systemIndigoColor(): NSColor {}

    public static function systemMintColor(): NSColor {}

    public static function systemCyanColor(): NSColor {}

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
