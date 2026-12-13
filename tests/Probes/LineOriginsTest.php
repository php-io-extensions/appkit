<?php

declare(strict_types=1);

// Site ctframe-line-origins-negative-length (outcome 2): CTFrameGetLineOrigins over a range with a negative length.

beforeEach(fn () => requireProbeBuild());

it('refuses a negative length, which Core Text dies on (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
    $font = CTFont::createWithFontDescriptor(CTFontManagerCreateFontDescriptorsFromURL(NSURL::fileURLWithPath('/System/Library/Fonts/Helvetica.ttc'))[0], 32.0, null);
    $string = NSAttributedString::initWithStringAttributes('Hamburgefonstiv', [NSFontAttributeName => $font]);
    $path = CGPath::createMutable();
    $path->moveToPoint(null, 0.0, 0.0);
    $path->addLineToPoint(null, 1000.0, 0.0);
    $path->addLineToPoint(null, 1000.0, 200.0);
    $path->addLineToPoint(null, 0.0, 200.0);
    $path->closeSubpath();
    $frame = CTFramesetter::createWithAttributedString($string)->createFrame(new CFRange(0, 0), $path, null);
    $frame->getLineOrigins(new CFRange(0, -1), $origins);
    PHP;

    $kept = probeRun($code, null);
    $off = probeRun($code, 'ctframe-line-origins-negative-length');

    expect($kept['signal'])->toBeNull()
        ->and($kept['stdout'])->toContain('REFUSED ValueError')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
