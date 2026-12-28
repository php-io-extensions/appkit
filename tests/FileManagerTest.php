<?php

declare(strict_types=1);

it('has the default file manager', function (): void {
    expect(NSFileManager::defaultManager())->toBeInstanceOf(NSFileManager::class)
        ->and(NSFileManager::defaultManager())->toBe(NSFileManager::defaultManager());
});

it('moves an item to the trash and says where it is now', function (): void {
    $path = tempnam(sys_get_temp_dir(), 'appkit-trash-');
    file_put_contents($path, 'trashed');
    $resulting = 'unset';
    $error = 'unset';

    $trashed = NSFileManager::defaultManager()->trashItemAtURLResultingItemURLError(NSURL::fileURLWithPath($path), $resulting, $error);
    $now = $resulting instanceof NSURL ? $resulting->path() : null;
    $text = is_null($now) ? null : file_get_contents($now);

    if (! is_null($now)) {
        unlink($now);
    }

    expect($trashed)->toBeTrue()
        ->and($error)->toBeNull()
        ->and(file_exists($path))->toBeFalse()
        ->and($now)->not->toBe($path)
        ->and($text)->toBe('trashed');
});

it('returns false with the error for an item that is not there', function (): void {
    $resulting = 'unset';
    $error = 'unset';

    $trashed = NSFileManager::defaultManager()->trashItemAtURLResultingItemURLError(
        NSURL::fileURLWithPath(sys_get_temp_dir().'/appkit-no-such-item-'.bin2hex(random_bytes(6))),
        $resulting,
        $error,
    );

    expect($trashed)->toBeFalse()
        ->and($resulting)->toBeNull()
        ->and($error)->toBeInstanceOf(NSError::class)
        ->and($error->domain())->toBe('NSCocoaErrorDomain')
        ->and($error->code())->toBe(4);
});
