<?php

declare(strict_types=1);

it('registers the Aqua and dark Aqua appearance names with the strings AppKit defines', function (): void {
    expect(NSAppearanceNameAqua)->toBe('NSAppearanceNameAqua')
        ->and(NSAppearanceNameDarkAqua)->toBe('NSAppearanceNameDarkAqua');
});

it('looks up an appearance by name', function (): void {
    expect(NSAppearance::appearanceNamed(NSAppearanceNameDarkAqua)->name())->toBe(NSAppearanceNameDarkAqua)
        ->and(NSAppearance::appearanceNamed(NSAppearanceNameAqua)->name())->toBe(NSAppearanceNameAqua);
});

it('sets the application appearance and reads it back, then follows the system again with null', function (): void {
    $app = NSApplication::sharedApplication();
    $app->finishLaunching();
    $kept = $app->appearance();

    $app->setAppearance(NSAppearance::appearanceNamed(NSAppearanceNameDarkAqua));
    expect($app->appearance()->name())->toBe(NSAppearanceNameDarkAqua);

    $app->setAppearance(NSAppearance::appearanceNamed(NSAppearanceNameAqua));
    expect($app->appearance()->name())->toBe(NSAppearanceNameAqua);

    $app->setAppearance(null);
    expect($app->appearance())->toBeNull();

    $app->setAppearance($kept);
});
