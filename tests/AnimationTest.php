<?php

declare(strict_types=1);

it('reads a layer\'s opacity, and has no presentation layer before the layer is committed', function (): void {
    $layer = CALayer::layer();

    expect($layer->opacity())->toEqualWithDelta(1.0, 0.0001)
        ->and($layer->presentationLayer())->toBeNull();
});

it('keeps the corner radius a layer is given, from 0 at first', function (): void {
    $layer = CALayer::layer();

    expect($layer->cornerRadius())->toEqualWithDelta(0.0, 0.0001);

    $layer->setCornerRadius(8.0);

    expect($layer->cornerRadius())->toEqualWithDelta(8.0, 0.0001);
});

it('opens a group whose current context keeps the duration and the implicit-animation flag it is given', function (): void {
    NSAnimationContext::beginGrouping();
    $context = NSAnimationContext::currentContext();
    $context->setDuration(0.35);
    $context->setAllowsImplicitAnimation(true);

    expect($context)->toBeInstanceOf(NSAnimationContext::class)
        ->and($context->duration())->toEqualWithDelta(0.35, 0.0001)
        ->and($context->allowsImplicitAnimation())->toBeTrue();

    NSAnimationContext::endGrouping();
});

it('keeps the timing function a group is given, none at first', function (): void {
    NSAnimationContext::beginGrouping();
    $context = NSAnimationContext::currentContext();
    $before = $context->timingFunction();
    $easeOut = CAMediaTimingFunction::functionWithName(kCAMediaTimingFunctionEaseOut);
    $context->setTimingFunction($easeOut);
    $set = $context->timingFunction();
    $context->setTimingFunction(null);
    $cleared = $context->timingFunction();
    NSAnimationContext::endGrouping();

    expect($before)->toBeNull()
        ->and($set)->toBe($easeOut)
        ->and($cleared)->toBeNull();
});

it('makes a timing function by name for each constant, and from control points', function (): void {
    $names = [kCAMediaTimingFunctionLinear, kCAMediaTimingFunctionEaseIn, kCAMediaTimingFunctionEaseOut, kCAMediaTimingFunctionEaseInEaseOut, kCAMediaTimingFunctionDefault];
    $made = array_map(fn (string $name) => CAMediaTimingFunction::functionWithName($name), $names);
    $curve = CAMediaTimingFunction::functionWithControlPoints(0.25, 0.1, 0.25, 1.0);

    expect($names)->toBe(['linear', 'easeIn', 'easeOut', 'easeInEaseOut', 'default'])
        ->and($made)->each->toBeInstanceOf(CAMediaTimingFunction::class)
        ->and($curve)->toBeInstanceOf(CAMediaTimingFunction::class)
        ->and(fn () => CAMediaTimingFunction::functionWithName('noSuchName'))->toThrow(AppKitException::class, 'unknown timing function name');
});

it('gives a view the alpha value it is set to, outside a group at once', function (): void {
    $view = NSView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));

    expect($view->alphaValue())->toEqualWithDelta(1.0, 0.0001);

    $view->setAlphaValue(0.25);

    expect($view->alphaValue())->toEqualWithDelta(0.25, 0.0001);
});

it('moves a view\'s bounds origin and leaves its frame where it was', function (): void {
    $view = NSView::initWithFrame(new NSRect(10.0, 20.0, 100.0, 50.0));

    $view->setBoundsOrigin(new NSPoint(0.0, -30.0));

    expect($view->bounds()->x)->toEqualWithDelta(0.0, 0.0001)
        ->and($view->bounds()->y)->toEqualWithDelta(-30.0, 0.0001)
        ->and($view->frame()->x)->toEqualWithDelta(10.0, 0.0001)
        ->and($view->frame()->y)->toEqualWithDelta(20.0, 0.0001);
});

it('wraps a double in an NSNumber', function (): void {
    $number = NSNumber::numberWithDouble(0.25);

    expect($number)->toBeInstanceOf(NSNumber::class)
        ->and($number->doubleValue())->toBe(0.25)
        ->and($number->integerValue())->toBe(0);
});

it('sets a layer\'s opacity', function (): void {
    $layer = CALayer::layer();
    $layer->setOpacity(0.5);

    expect($layer->opacity())->toEqualWithDelta(0.5, 0.0001);
});

it('makes a basic animation of a key path, with Core Animation\'s defaults', function (): void {
    $animation = CABasicAnimation::animationWithKeyPath('opacity');

    expect($animation)->toBeInstanceOf(CABasicAnimation::class)
        ->and($animation)->toBeInstanceOf(CAPropertyAnimation::class)
        ->and($animation)->toBeInstanceOf(CAAnimation::class)
        ->and($animation->className())->toBe('CABasicAnimation')
        ->and($animation->keyPath())->toBe('opacity')
        ->and($animation->duration())->toBe(0.0)
        ->and($animation->beginTime())->toBe(0.0)
        ->and($animation->timingFunction())->toBeNull()
        ->and($animation->fillMode())->toBe(kCAFillModeRemoved)
        ->and($animation->isRemovedOnCompletion())->toBeTrue()
        ->and($animation->isAdditive())->toBeFalse()
        ->and($animation->fromValue())->toBeNull()
        ->and($animation->toValue())->toBeNull()
        ->and($animation->byValue())->toBeNull();
});

it('keeps what a basic animation is given: its values, timing and key path', function (): void {
    $animation = CABasicAnimation::animationWithKeyPath('opacity');
    $animation->setFromValue(NSNumber::numberWithDouble(0.0));
    $animation->setToValue(NSNumber::numberWithDouble(1.0));
    $animation->setByValue(null);
    $animation->setDuration(0.75);
    $animation->setBeginTime(2.0);
    $animation->setTimingFunction(CAMediaTimingFunction::functionWithName(kCAMediaTimingFunctionEaseOut));
    $animation->setFillMode(kCAFillModeBackwards);
    $animation->setRemovedOnCompletion(false);
    $animation->setAdditive(true);
    $animation->setKeyPath('transform.translation.x');

    expect($animation->fromValue())->toBeInstanceOf(NSNumber::class)
        ->and($animation->fromValue()->doubleValue())->toBe(0.0)
        ->and($animation->toValue()->doubleValue())->toBe(1.0)
        ->and($animation->duration())->toBe(0.75)
        ->and($animation->beginTime())->toBe(2.0)
        ->and($animation->timingFunction())->toBeInstanceOf(CAMediaTimingFunction::class)
        ->and($animation->fillMode())->toBe(kCAFillModeBackwards)
        ->and($animation->isRemovedOnCompletion())->toBeFalse()
        ->and($animation->isAdditive())->toBeTrue()
        ->and($animation->keyPath())->toBe('transform.translation.x');

    $animation->setTimingFunction(null);
    $animation->setKeyPath(null);

    expect($animation->timingFunction())->toBeNull()
        ->and($animation->keyPath())->toBeNull();
});

it('runs a copy of an animation on a layer under a key, and lets it go', function (): void {
    $layer = CALayer::layer();

    expect($layer->animationKeys())->toBeNull()
        ->and($layer->animationForKey('fade'))->toBeNull();

    $animation = CABasicAnimation::animationWithKeyPath('opacity');
    $animation->setToValue(NSNumber::numberWithDouble(0.25));
    $animation->setDuration(5.0);
    $layer->addAnimationForKey($animation, 'fade');
    $layer->addAnimationForKey(CABasicAnimation::animationWithKeyPath('transform.translation.x'), 'move');

    $running = $layer->animationForKey('fade');

    // The layer runs a copy: a change to the one that was added does not reach it.
    $animation->setDuration(9.0);

    expect($layer->animationKeys())->toBe(['fade', 'move'])
        ->and($running)->toBeInstanceOf(CABasicAnimation::class)
        ->and($running->isEqual($animation))->toBeFalse()
        ->and($running->keyPath())->toBe('opacity')
        ->and($running->toValue()->doubleValue())->toBe(0.25)
        ->and($running->duration())->toBe(5.0);

    $layer->removeAnimationForKey('fade');
    expect($layer->animationKeys())->toBe(['move']);

    $layer->removeAllAnimations();
    expect($layer->animationKeys())->toBeNull();
});

it('makes a plain animation of the class it is called on', function (): void {
    expect(CAAnimation::animation()->className())->toBe('CAAnimation')
        ->and(CABasicAnimation::animation())->toBeInstanceOf(CABasicAnimation::class);
});
