<?php

declare(strict_types=1);

it('gives the user\'s locale, and one by its identifier', function (): void {
    expect(NSLocale::currentLocale()->localeIdentifier())->not->toBe('')
        ->and(NSLocale::localeWithLocaleIdentifier('de_DE')->localeIdentifier())->toBe('de_DE');
});

it('writes a template\'s fields as a locale orders them', function (string $locale, string $order): void {
    $format = NSDateFormatter::dateFormatFromTemplateOptionsLocale('yMMMd', 0, NSLocale::localeWithLocaleIdentifier($locale));

    expect(preg_replace('/[^dMy]+/', ' ', $format))->toBe($order);
})->with([['en_US', 'MMM d y'], ['en_GB', 'd MMM y']]);

it('makes the hour of a template that of the locale\'s clock', function (): void {
    $hour = fn (string $locale): string => NSDateFormatter::dateFormatFromTemplateOptionsLocale('jm', 0, NSLocale::localeWithLocaleIdentifier($locale));

    expect($hour('en_US'))->toContain('h')->toContain('a')
        ->and($hour('de_DE'))->toContain('H')->not->toContain('a');
});

it('takes no locale, as AppKit does', function (): void {
    expect(NSDateFormatter::dateFormatFromTemplateOptionsLocale('yMMMd', 0, null))->toContain('y');
});
