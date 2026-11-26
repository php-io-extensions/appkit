<?php

/** @generate-class-entries */

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) NSAppearanceNameAqua)
 */
const NSAppearanceNameAqua = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) NSAppearanceNameDarkAqua)
 */
const NSAppearanceNameDarkAqua = UNKNOWN;

/**
 * @not-serializable
 */
class NSAppearance extends NSObject
{
    /** The named appearance, as AppKit answers (null when it answers nil). */
    public static function appearanceNamed(string $name): ?NSAppearance {}

    public function name(): string {}
}
