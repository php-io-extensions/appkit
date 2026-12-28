<?php

/** @generate-class-entries */

/**
 * @not-serializable
 */
class NSLocale extends NSObject
{
    /** The user's region settings as they are now; a locale taken before they change stays as it was. */
    public static function currentLocale(): NSLocale {}

    public static function localeWithLocaleIdentifier(string $ident): static {}

    public function localeIdentifier(): string {}
}
