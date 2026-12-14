<?php

declare(strict_types=1);

/** A width x height image over RGBA bytes, alpha ignored: what a framebuffer's RGBA8 dump becomes. */
function rgbx(int $width, int $height, string $bytes): ?CGImage
{
    return CGImage::create($width, $height, 8, 32, $width * 4, CGColorSpace::createWithName(kCGColorSpaceSRGB),
        kCGImageAlphaNoneSkipLast | kCGBitmapByteOrder32Big, CGDataProvider::createWithCFData(CFData::create(null, $bytes, strlen($bytes))), null, false, kCGRenderingIntentDefault);
}

it('copies bytes into a CFData', function (): void {
    $data = CFData::create(null, "\x01\x02\x03\x00\x05", 5);

    expect($data)->toBeInstanceOf(CFType::class)
        ->and($data->getLength())->toBe(5)
        ->and(CFData::create(null, '', 0)->getLength())->toBe(0)
        ->and(CFData::create(CFAllocator::getDefault(), 'abcd', 2)->getLength())->toBe(2)
        ->and((string) (new ReflectionMethod(CFData::class, 'create'))->getParameters()[0]->getType())->toBe('?CFAllocator')
        ->and($data->pointer())->not->toBe(0);
});

it('makes mutable data, sets its length, and gives the address of its bytes', function (): void {
    $data = CFData::createMutable(null, 0);

    expect($data)->toBeInstanceOf(CFData::class)
        ->and($data->getLength())->toBe(0);

    $data->setLength(16);
    $address = $data->getMutableBytePtr();
    $data->getBytes(new CFRange(0, 16), $zeros);

    expect($data->getLength())->toBe(16)
        ->and($address)->not->toBe(0)
        ->and($zeros)->toBe(str_repeat("\0", 16))
        ->and(CFData::createMutable(CFAllocator::getDefault(), 64)->getLength())->toBe(0);
});

it("gives the address the data's bytes are at", function (): void {
    // CFDataCreate copies from an address: what it reads at this one is what the data holds
    $data = CFData::create(null, 'abcdefgh', 8);
    CFData::create(null, $data->getMutableBytePtr(), 8)->getBytes(new CFRange(0, 8), $read);

    expect($read)->toBe('abcdefgh');
});

it('copies a range of the bytes into a by-reference string', function (): void {
    $data = CFData::create(null, "\x01\x02\x03\x00\x05", 5);
    $data->getBytes(new CFRange(1, 3), $middle);
    $data->getBytes(new CFRange(0, 5), $all);
    $data->getBytes(new CFRange(5, 0), $none);

    $typed = new class
    {
        public ?string $bytes = null;
    };
    $data->getBytes(new CFRange(3, 2), $typed->bytes);

    expect($middle)->toBe("\x02\x03\x00")
        ->and($all)->toBe("\x01\x02\x03\x00\x05")
        ->and($none)->toBe('')
        ->and($typed->bytes)->toBe("\x00\x05")
        ->and(new CFRange(2, 7))->toHaveProperties(['location' => 2, 'length' => 7]);
});

it('marshals a CFRange as an NSRange is: every property set, none negative', function (): void {
    $data = CFData::create(null, 'abcd', 4);

    expect(fn () => $data->getBytes(new CFRange(0, -1), $bytes))->toThrow(ValueError::class)
        ->and(fn () => $data->getBytes(new CFRange(-1, 1), $bytes))->toThrow(ValueError::class)
        ->and(fn () => $data->getBytes((new ReflectionClass(CFRange::class))->newInstanceWithoutConstructor(), $bytes))->toThrow(ValueError::class);
});

it("turns Core Foundation's own exception on a length it cannot allocate into AppKitException", function (): void {
    expect(fn () => CFData::createMutable(null, 0)->setLength(-1))->toThrow(AppKitException::class);
});

it('names colour spaces, and answers null for a name there is none for', function (): void {
    expect(CGColorSpace::createWithName(kCGColorSpaceSRGB))->toBeInstanceOf(CGColorSpace::class)
        ->and(kCGColorSpaceSRGB)->toBe('kCGColorSpaceSRGB')
        ->and(CGColorSpace::createWithName('no such space'))->toBeNull();
});

it('draws into memory through a bitmap context, copying under the copy blend mode', function (): void {
    $info = kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little;
    $srgb = CGColorSpace::createWithName(kCGColorSpaceSRGB);
    // B G R A: a premultiplied translucent pixel, then a transparent one
    $source = "\x10\x20\x30\x80\x00\x00\x00\x00";
    $image = CGImage::create(2, 1, 8, 32, 8, $srgb, $info, CGDataProvider::createWithCFData(CFData::create(null, $source, 8)), null, false, kCGRenderingIntentDefault);
    $into = function (CGBlendMode $mode) use ($image, $info, $srgb): string {
        $memory = CFData::createMutable(null, 0);
        $memory->setLength(8);
        $address = $memory->getMutableBytePtr();
        CFData::create(null, str_repeat("\xff", 8), 8)->getBytes(new CFRange(0, 8), $opaque);
        $context = CGBitmapContext::create($address, 2, 1, 8, 8, $srgb, $info);
        // fill the memory opaque white first, through the same context
        $white = CGImage::create(2, 1, 8, 32, 8, $srgb, $info, CGDataProvider::createWithCFData(CFData::create(null, $opaque, 8)), null, false, kCGRenderingIntentDefault);
        $context->setBlendMode(CGBlendMode::COPY);
        $context->drawImage(new NSRect(0.0, 0.0, 2.0, 1.0), $white);
        $context->setBlendMode($mode);
        $context->drawImage(new NSRect(0.0, 0.0, 2.0, 1.0), $image);
        $memory->getBytes(new CFRange(0, 8), $bytes);

        return $bytes;
    };

    expect(CGBitmapContext::create(0, 4, 4, 8, 16, $srgb, $info))->toBeInstanceOf(CGBitmapContext::class)
        ->and(CGBitmapContext::create(0, 4, 4, 8, 16, $srgb, $info))->toBeInstanceOf(CGContext::class)
        ->and($into(CGBlendMode::COPY))->toBe($source)
        ->and(substr($into(CGBlendMode::NORMAL), 4))->toBe("\xff\xff\xff\xff");
});

it('fills rectangles with an RGB fill color through a bitmap context, and answers the context memory address', function (): void {
    $info = kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little;
    $srgb = CGColorSpace::createWithName(kCGColorSpaceSRGB);
    $memory = CFData::createMutable(null, 0);
    $memory->setLength(16);
    $address = $memory->getMutableBytePtr();
    $context = CGBitmapContext::create($address, 2, 2, 8, 8, $srgb, $info);

    // user space has its origin at the bottom left, memory starts at the top row
    $context->setRGBFillColor(1.0, 0.0, 0.0, 1.0);
    $context->fillRect(new NSRect(0.0, 0.0, 1.0, 1.0));
    $context->setRGBFillColor(0.0, 0.0, 1.0, 0.5);
    $context->fillRect(new NSRect(1.0, 1.0, 1.0, 1.0));
    $memory->getBytes(new CFRange(0, 16), $bytes);

    // B G R A per pixel: top row (clear, half blue premultiplied), bottom row (red, clear)
    expect($bytes)->toBe("\x00\x00\x00\x00\x80\x00\x00\x80\x00\x00\xff\xff\x00\x00\x00\x00")
        ->and($context->getData())->toBe($address)
        ->and(CGBitmapContext::create(0, 2, 2, 8, 8, $srgb, $info)->getData())->not->toBe(0);
});

it("gives a colour space's ICC profile", function (): void {
    $icc = CGColorSpace::createWithName(kCGColorSpaceSRGB)->copyICCData();

    expect($icc)->toBeInstanceOf(CFData::class)
        ->and($icc->getLength())->toBeGreaterThan(128);
});

it('makes an image from bytes', function (): void {
    $image = rgbx(3, 2, str_repeat("\xff\x80\x00\xff", 6));

    expect($image)->toBeInstanceOf(CGImage::class)
        ->and([$image->getWidth(), $image->getHeight()])->toBe([3, 2])
        ->and(CGDataProvider::createWithCFData(CFData::create(null, 'abcd', 4)))->toBeInstanceOf(CGDataProvider::class)
        ->and(CGDataProvider::createWithCFData(CFData::create(null, '', 0)))->toBeNull();
});

it('carries the Core Graphics values of its constants', function (): void {
    expect([kCGImageAlphaNone, kCGImageAlphaPremultipliedLast, kCGImageAlphaPremultipliedFirst, kCGImageAlphaLast, kCGImageAlphaFirst, kCGImageAlphaNoneSkipLast, kCGImageAlphaNoneSkipFirst])->toBe([0, 1, 2, 3, 4, 5, 6])
        ->and([kCGBitmapByteOrderDefault, kCGBitmapByteOrder32Little, kCGBitmapByteOrder32Big])->toBe([0, 2 << 12, 4 << 12])
        ->and(kCGRenderingIntentDefault)->toBe(0);
});

it('answers null for a description Core Graphics refuses', function (Closure $create): void {
    expect($create())->toBeNull();
})->with([
    'too few bytes' => [fn () => rgbx(3, 2, str_repeat('x', 23))],
    'no width' => [fn () => rgbx(0, 2, 'abcd')],
    'a negative width' => [fn () => rgbx(-1, 2, 'abcd')],
    'a row shorter than its pixels' => [fn () => CGImage::create(3, 2, 8, 32, 11, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaNoneSkipLast, CGDataProvider::createWithCFData(CFData::create(null, str_repeat('x', 24), 24)), null, false, 0)],
    'more bits a component than a pixel' => [fn () => CGImage::create(3, 2, 8, 4, 12, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaNoneSkipLast, CGDataProvider::createWithCFData(CFData::create(null, str_repeat('x', 24), 24)), null, false, 0)],
    'more bits a component than 32' => [fn () => CGImage::create(2, 2, 33, 132, 64, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaNoneSkipLast, CGDataProvider::createWithCFData(CFData::create(null, str_repeat('x', 128), 128)), null, false, 0)],
    'no provider' => [fn () => CGImage::create(2, 2, 8, 32, 8, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaNoneSkipLast, null, null, false, 0)],
]);

it('hands Core Graphics a decode array, two values per colour component, and refuses a shorter one', function (): void {
    $provider = CGDataProvider::createWithCFData(CFData::create(null, str_repeat("\xff\x00\x00\xff", 4), 16));
    $space = CGColorSpace::createWithName(kCGColorSpaceSRGB);
    $inverted = CGImage::create(2, 2, 8, 32, 8, $space, kCGImageAlphaNoneSkipLast, $provider, [1.0, 0.0, 1.0, 0.0, 1.0, 0.0], false, 0);

    expect($inverted)->toBeInstanceOf(CGImage::class)
        ->and(fn () => CGImage::create(2, 2, 8, 32, 8, $space, kCGImageAlphaNoneSkipLast, $provider, [0.0, 1.0], false, 0))
        ->toThrow(ValueError::class, 'must hold 6 values for that colour space, 2 given');
});

it('shows an image made from bytes as a view\'s layer contents, and clears it', function (): void {
    $window = newWindow();
    $view = NSView::initWithFrame(new NSRect(0.0, 0.0, 30.0, 20.0));
    $window->contentView()->addSubview($view);

    $image = rgbx(3, 2, str_repeat("\xff\x80\x00\xff", 6));
    $view->setWantsLayer(true);
    $view->layer()->setContents($image);
    expect($view->wantsLayer())->toBeTrue()
        ->and($view->layer()->contents())->toBe($image);
    $view->layer()->setContents(null);
    expect($view->layer()->contents())->toBeNull()
        ->and($window->backingScaleFactor())->toBeGreaterThanOrEqual(1.0);
});

it('refuses a byte count past the string and a null address with a byte count', function (Closure $call, string $message) {
    expect($call)->toThrow(ValueError::class, $message);
})->with([
    'past the string' => [fn () => CFData::create(null, 'abcd', 5), 'must not exceed the 4 bytes of $bytes'],
    'null address' => [fn () => CFData::create(null, 0, 4), 'must not be a null address when $length is above 0'],
]);

it('passes an empty null address and a negative length to Core Foundation', function () {
    expect(CFData::create(null, 0, 0)->getLength())->toBe(0)
        ->and(CFData::create(null, 'abcd', -1))->toBeNull();
});

it('boxes a CGColorRef as a CGColor', function (): void {
    $color = NSColor::colorWithRedGreenBlueAlpha(0.0, 0.0, 1.0, 1.0)->CGColor();

    expect($color)->toBeInstanceOf(CGColor::class)
        ->and(get_parent_class(CGColor::class))->toBe(CFType::class)
        ->and($color->copyDescription())->toContain('CGColor');
});

it('answers the default allocator', function (): void {
    $allocator = CFAllocator::getDefault();

    expect($allocator)->toBeInstanceOf(CFAllocator::class)
        ->and(get_parent_class(CFAllocator::class))->toBe(CFType::class)
        ->and(CFAllocator::getDefault())->toBe($allocator);
});

it('carries the CGError values', function (): void {
    expect([kCGErrorSuccess, kCGErrorFailure, kCGErrorIllegalArgument, kCGErrorInvalidConnection, kCGErrorInvalidContext, kCGErrorCannotComplete,
        kCGErrorNotImplemented, kCGErrorRangeCheck, kCGErrorTypeCheck, kCGErrorInvalidOperation, kCGErrorNoneAvailable])
        ->toBe([0, 1000, 1001, 1002, 1003, 1004, 1006, 1007, 1008, 1010, 1011]);
});

it('builds CGPath, strokes, gradients, transparency layers, and converts u16 via vDSP', function (): void {
    $info = kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little;
    $srgb = CGColorSpace::createWithName(kCGColorSpaceSRGB);
    $memory = CFData::createMutable(null, 0);
    $memory->setLength(16 * 16 * 4);
    $address = $memory->getMutableBytePtr();
    $ctx = CGBitmapContext::create($address, 16, 16, 8, 16 * 4, $srgb, $info);

    $ctx->clearRect(new NSRect(0.0, 0.0, 16.0, 16.0));
    $path = CGPath::createMutable();
    $path->moveToPoint(null, 0.0, 0.0);
    $path->addLineToPoint(null, 16.0, 0.0);
    $path->addLineToPoint(null, 16.0, 16.0);
    $path->addLineToPoint(null, 0.0, 16.0);
    $path->closeSubpath();

    $grad = CGGradient::createWithColorComponents($srgb, [1.0, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, 1.0], [0.0, 1.0], 2);
    $ctx->saveGState();
    $ctx->addPath($path);
    $ctx->clip();
    $ctx->drawLinearGradient($grad, new NSPoint(0.0, 0.0), new NSPoint(16.0, 0.0), kCGGradientDrawsBeforeStartLocation | kCGGradientDrawsAfterEndLocation);
    $ctx->restoreGState();

    $ctx->beginTransparencyLayer(null);
    $ctx->setRGBStrokeColor(0.0, 1.0, 0.0, 1.0);
    $ctx->setLineWidth(2.0);
    $ctx->setLineCap(CGLineCap::ROUND);
    $ctx->setLineJoin(CGLineJoin::BEVEL);
    $ctx->setMiterLimit(10.0);
    $ctx->setLineDash(0.0, [], 0);
    $ctx->addPath($path);
    $ctx->strokePath();
    $ctx->endTransparencyLayer();
    $ctx->flush();

    expect($ctx->createImage())->toBeInstanceOf(CGImage::class);

    // vDSP_vfltu16 + vDSP_vfixu16 stride-2 conversion from uint32[] to uint16[]
    $src = CFData::create(null, pack('V*', 42, 100, 65535), 12);
    $tmp = CFData::createMutable(null, 0);
    $tmp->setLength(12);
    $dst = CFData::createMutable(null, 0);
    $dst->setLength(6);

    vDSP_vfltu16($src->getMutableBytePtr(), 2, $tmp->getMutableBytePtr(), 1, 3);
    vDSP_vfixu16($tmp->getMutableBytePtr(), 1, $dst->getMutableBytePtr(), 1, 3);
    $dst->getBytes(new CFRange(0, 6), $out);

    expect(array_values(unpack('v*', $out)))->toBe([42, 100, 65535]);
});

it('copies two columns of three-wide rows of doubles into two-wide rows with vDSP_mmovD', function (): void {
    // Three records of an id word, then x and y: the x and y pairs are copied out as CGPoints lie.
    $src = CFData::create(null, pack('Qee', 7, 1.5, 2.5).pack('Qee', 8, 3.5, 4.5).pack('Qee', 9, 5.5, 6.5), 72);
    $dst = CFData::createMutable(null, 0);
    $dst->setLength(48);

    vDSP_mmovD($src->getMutableBytePtr() + 8, $dst->getMutableBytePtr(), 2, 3, 3, 2);
    $dst->getBytes(new CFRange(0, 48), $out);

    expect(array_values(unpack('e*', $out)))->toBe([1.5, 2.5, 3.5, 4.5, 5.5, 6.5]);
});

it("sets a line in a font file's face and draws it in the context's fill colour, or clips to its glyphs", function (): void {
    $faces = CTFontManagerCreateFontDescriptorsFromURL(NSURL::fileURLWithPath('/System/Library/Fonts/Helvetica.ttc'));
    $font = CTFont::createWithFontDescriptor($faces[0], 32.0, null);
    $line = CTLine::createWithAttributedString(NSAttributedString::initWithStringAttributes('Hello', [
        NSFontAttributeName => $font,
        kCTForegroundColorFromContextAttributeName => true,
    ]));
    $width = $line->getTypographicBounds($ascent, $descent, $leading);

    $info = kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little;
    $srgb = CGColorSpace::createWithName(kCGColorSpaceSRGB);
    $draw = function (CGTextDrawingMode $mode) use ($line, $info, $srgb): array {
        $memory = CFData::createMutable(null, 0);
        $memory->setLength(120 * 48 * 4);
        $context = CGBitmapContext::create($memory->getMutableBytePtr(), 120, 48, 8, 120 * 4, $srgb, $info);
        $context->setRGBFillColor(1.0, 0.0, 0.0, 1.0);
        $context->setTextMatrix(new CGAffineTransform(1.0, 0.0, 0.0, 1.0, 0.0, 0.0));
        $context->setTextDrawingMode($mode);
        $context->setTextPosition(4.0, 12.0);
        $line->draw($context);
        if ($mode === CGTextDrawingMode::CLIP) {
            $context->setRGBFillColor(0.0, 0.0, 1.0, 1.0);
            $context->fillRect(new NSRect(0.0, 0.0, 120.0, 48.0));
        }
        $memory->getBytes(new CFRange(0, 120 * 48 * 4), $bytes);

        // B G R A per pixel: the count of inked pixels, and of those holding any other channel than $channel
        $inked = 0;
        $stray = 0;
        foreach (str_split($bytes, 4) as $pixel) {
            if ($pixel[3] !== "\x00") {
                $inked++;
                $stray += (int) ($mode === CGTextDrawingMode::CLIP ? ($pixel[1] !== "\x00" || $pixel[2] !== "\x00") : ($pixel[0] !== "\x00" || $pixel[1] !== "\x00"));
            }
        }

        return [$inked, $stray];
    };
    [$filled, $notRed] = $draw(CGTextDrawingMode::FILL);
    [$clipped, $notBlue] = $draw(CGTextDrawingMode::CLIP);

    expect(count($faces))->toBeGreaterThan(1)
        ->and($faces[0])->toBeInstanceOf(CTFontDescriptor::class)
        ->and($line->getGlyphCount())->toBe(5)
        ->and($width)->toBeGreaterThan(60.0)->toBeLessThan(90.0)
        ->and($ascent)->toBeGreaterThan(20.0)
        ->and($descent)->toBeGreaterThan(0.0)
        ->and($leading)->toBe(0.0)
        ->and($filled)->toBeGreaterThan(300)
        ->and($notRed)->toBe(0)
        ->and($clipped)->toBeGreaterThan(300)->toBeLessThan(120 * 48 / 2)
        ->and($notBlue)->toBe(0)
        ->and(CTFontManagerCreateFontDescriptorsFromURL(NSURL::fileURLWithPath('/no/such/font.ttf')))->toBeNull()
        ->and(fn () => NSAttributedString::initWithStringAttributes('x', [NSFontAttributeName => []]))
        ->toThrow(TypeError::class, 'must be string, int, float, bool, NSObject or CFType, array given')
        ->and(fn () => NSAttributedString::initWithStringAttributes('x', [NSForegroundColorAttributeName => NSColor::colorWithRedGreenBlueAlpha(1.0, 0.0, 0.0, 1.0)->CGColor()]))
        ->toThrow(TypeError::class, 'must be an NSColor, CGColor given');
});

it('sets text into a frame and reads its lines\' baseline origins', function (): void {
    $font = CTFont::createWithFontDescriptor(CTFontManagerCreateFontDescriptorsFromURL(NSURL::fileURLWithPath('/System/Library/Fonts/Helvetica.ttc'))[0], 12.0, null);
    $string = NSAttributedString::initWithStringAttributes("Hamburgefonstiv\nsecond line", [NSFontAttributeName => $font]);
    $box = CGPath::createMutable();
    $box->moveToPoint(null, 0.0, 0.0);
    $box->addLineToPoint(null, 400.0, 0.0);
    $box->addLineToPoint(null, 400.0, 100.0);
    $box->addLineToPoint(null, 0.0, 100.0);
    $box->closeSubpath();
    $framesetter = CTFramesetter::createWithAttributedString($string);
    $frame = $framesetter->createFrame(new CFRange(0, 0), $box, null);

    $frame->getLineOrigins(new CFRange(0, 0), $all);
    $frame->getLineOrigins(new CFRange(1, 5), $tail);
    $frame->getLineOrigins(new CFRange(9, 1), $past);

    // y up from the box's bottom: Core Text sets Helvetica 12's first baseline 12 below the top, the next 15 lower
    expect($frame)->toBeInstanceOf(CTFrame::class)
        ->and($all)->toHaveCount(2)
        ->and($all[0])->toBeInstanceOf(NSPoint::class)
        ->and([$all[0]->x, $all[0]->y, $all[1]->x, $all[1]->y])->toBe([0.0, 88.0, 0.0, 73.0])
        ->and($tail)->toHaveCount(1)
        ->and($tail[0]->y)->toBe(73.0)
        ->and($past)->toBe([])
        ->and($framesetter->createFrame(new CFRange(500, 3), $box, null))->toBeNull()
        ->and(fn () => $frame->getLineOrigins(new CFRange(0, -1), $refused))
        ->toThrow(ValueError::class, 'must have a non-negative location and length');
});

it('measures the frame a width wraps text into, and draws the frame', function (): void {
    $font = CTFont::createWithFontDescriptor(CTFontManagerCreateFontDescriptorsFromURL(NSURL::fileURLWithPath('/System/Library/Fonts/Helvetica.ttc'))[0], 12.0, null);
    $text = 'Hamburgefonstiv is set on more than one line here';
    $string = NSAttributedString::initWithStringAttributes($text, [
        NSFontAttributeName => $font,
        kCTForegroundColorFromContextAttributeName => true,
    ]);
    $framesetter = CTFramesetter::createWithAttributedString($string);

    $wrapped = $framesetter->suggestFrameSizeWithConstraints(new CFRange(0, 0), null, new NSSize(100.0, PHP_FLOAT_MAX), $fit);
    $single = $framesetter->suggestFrameSizeWithConstraints(new CFRange(0, 0), null, new NSSize(PHP_FLOAT_MAX, PHP_FLOAT_MAX), $all);
    $short = $framesetter->suggestFrameSizeWithConstraints(new CFRange(0, 0), null, new NSSize(100.0, 20.0), $cut);

    $box = CGPath::createMutable();
    $box->moveToPoint(null, 0.0, 0.0);
    $box->addLineToPoint(null, 100.0, 0.0);
    $box->addLineToPoint(null, 100.0, 64.0);
    $box->addLineToPoint(null, 0.0, 64.0);
    $box->closeSubpath();
    $frame = $framesetter->createFrame(new CFRange(0, 0), $box, null);
    $frame->getLineOrigins(new CFRange(0, 0), $origins);

    $memory = CFData::createMutable(null, 0);
    $memory->setLength(100 * 64 * 4);
    $context = CGBitmapContext::create($memory->getMutableBytePtr(), 100, 64, 8, 100 * 4, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
    $context->setRGBFillColor(1.0, 0.0, 0.0, 1.0);
    $context->setTextMatrix(new CGAffineTransform(1.0, 0.0, 0.0, 1.0, 0.0, 0.0));
    $frame->draw($context);
    $memory->getBytes(new CFRange(0, 100 * 64 * 4), $bytes);

    // The rows that hold ink, counted from the top: the frame's lines sit one under the other.
    $inked_rows = 0;
    foreach (str_split($bytes, 100 * 4) as $row) {
        $inked_rows += (int) (trim($row, "\x00") !== '');
    }

    expect($wrapped)->toBeInstanceOf(NSSize::class)
        ->and($wrapped->width)->toBeGreaterThan(50.0)->toBeLessThanOrEqual(100.0)
        ->and($wrapped->height)->toBe(count($origins) * 15.0)
        ->and(count($origins))->toBeGreaterThan(2)
        ->and($fit)->toBeInstanceOf(CFRange::class)
        ->and([$fit->location, $fit->length])->toBe([0, strlen($text)])
        ->and($single->height)->toBe(15.0)
        ->and($single->width)->toBeGreaterThan(200.0)
        ->and([$all->location, $all->length])->toBe([0, strlen($text)])
        ->and($short->height)->toBe(15.0)
        ->and($cut->length)->toBeGreaterThan(0)->toBeLessThan(strlen($text))
        ->and($inked_rows)->toBeGreaterThan(count($origins) * 8)
        ->and(fn () => $framesetter->suggestFrameSizeWithConstraints(new CFRange(0, -1), null, new NSSize(100.0, 20.0), $refused))
        ->toThrow(ValueError::class, 'must have a non-negative location and length');
});

it("answers a font's own descriptor, which for a variable font file's graphics font is its default face", function (): void {
    $file = NSURL::fileURLWithPath('/System/Library/Fonts/SFNS.ttf');
    $advance = function (CTFont $font): float {
        $line = CTLine::createWithAttributedString(NSAttributedString::initWithStringAttributes('Hamburgefonstiv', [NSFontAttributeName => $font]));

        return $line->getTypographicBounds($ascent, $descent, $leading);
    };

    $provider = CGDataProvider::createWithURL($file);
    $default = CTFont::createWithGraphicsFont(CGFont::createWithDataProvider($provider), 32.0, null, null);
    $descriptor = $default->copyFontDescriptor();
    $again = CTFont::createWithFontDescriptor($descriptor, 32.0, null);
    $first_instance = CTFont::createWithFontDescriptor(CTFontManagerCreateFontDescriptorsFromURL($file)[0], 32.0, null);

    // Core Text lists the file's named instances, the first of them a compressed one; the graphics
    // font is the file's default face, the regular.
    expect($provider)->toBeInstanceOf(CGDataProvider::class)
        ->and($descriptor)->toBeInstanceOf(CTFontDescriptor::class)
        ->and($advance($again))->toBe($advance($default))
        ->and($advance($default))->toBeGreaterThan($advance($first_instance) * 2)
        ->and(CGDataProvider::createWithURL(NSURL::fileURLWithPath('/no/such/font.ttf')))->toBeNull();
});
