<?php

declare(strict_types=1);

it('reads a PNG as a bitmap representation with its pixel size and a CGImage of it', function (): void {
    // 32 x 32 RGBA, four flat quarters.
    $path = tempnam(sys_get_temp_dir(), 'imagerep').'.png';
    file_put_contents($path, base64_decode(
        'iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAANklEQVR4nO3OsREAAAQEQaXrHD18IFnm0p+tqZqk+w4DAAAAAAAAeAbcRmfFBwAAAAAAAPALWNco/D2stuYLAAAAAElFTkSuQmCC',
    ));

    try {
        $rep = NSImageRep::imageRepWithContentsOfFile($path);

        expect($rep)->toBeInstanceOf(NSBitmapImageRep::class)
            ->and($rep->pixelsWide())->toBe(32)
            ->and($rep->pixelsHigh())->toBe(32);

        $image = $rep->CGImage();

        expect($image)->toBeInstanceOf(CGImage::class)
            ->and($image->getWidth())->toBe(32)
            ->and($image->getHeight())->toBe(32)
            ->and(NSImageRep::imageRepWithContentsOfFile($path.'.missing'))->toBeNull();
    } finally {
        unlink($path);
    }
});
