<?php

declare(strict_types=1);

/** A left click (down, then up) posted to $window at $point, in its base coordinates. */
function postClick(NSApplication $app, NSWindow $window, NSPoint $point): void
{
    // postEventAtStart(…, false) appends: the press goes first.
    foreach ([NSEventType::LEFT_MOUSE_DOWN, NSEventType::LEFT_MOUSE_UP] as $type) {
        $app->postEventAtStart(NSEvent::mouseEventWithTypeLocationModifierFlagsTimestampWindowNumberContextEventNumberClickCountPressure(
            $type, $point, 0, 0.0, $window->windowNumber(), null, 0, 1, $type === NSEventType::LEFT_MOUSE_DOWN ? 1.0 : 0.0,
        ), false);
    }
}

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
    $this->app->setActivationPolicy(NSApplicationActivationPolicy::REGULAR);
    $this->window = newWindow(300, 200);
    // AppKit scales a click's location by the window's opening animation, and animates none at this level.
    $this->window->setLevel(NSScreenSaverWindowLevel);
    $this->view = NSView::initWithFrame(new NSRect(0.0, 0.0, 300.0, 200.0));
    $this->window->setContentView($this->view);
    $this->window->makeKeyAndOrderFront(null);
    $this->app->activateIgnoringOtherApps(true);
    // macOS 26 drops a press on a window that is not on screen yet: AppKit says when it is.
    pumpUntil($this->app, fn (): bool => ($this->window->occlusionState() & NSWindowOcclusionState::VISIBLE->value) !== 0);
});

afterEach(function (): void {
    $this->window->close();
    pumpQueued($this->app);
});

it('makes a click recognizer of the class it is called on, with AppKit\'s defaults', function (): void {
    $target = new ObjCTarget(fn () => null);
    $click = NSClickGestureRecognizer::initWithTargetAction($target, ObjCTarget::ACTION);
    $plain = NSGestureRecognizer::initWithTargetAction(null, null);

    expect($click)->toBeInstanceOf(NSClickGestureRecognizer::class)
        ->and($plain)->toBeInstanceOf(NSGestureRecognizer::class)
        ->and($plain)->not->toBeInstanceOf(NSClickGestureRecognizer::class)
        ->and($click->isEnabled())->toBeTrue()
        ->and($click->state())->toBe(NSGestureRecognizerState::POSSIBLE)
        ->and($click->buttonMask())->toBe(1)
        ->and($click->numberOfClicksRequired())->toBe(1)
        ->and($click->view())->toBeNull();
});

it('keeps enabled, the button mask and the clicks required it is given', function (): void {
    $click = NSClickGestureRecognizer::initWithTargetAction(null, null);
    $click->setEnabled(false);
    $click->setButtonMask(0x2);
    $click->setNumberOfClicksRequired(2);

    expect($click->isEnabled())->toBeFalse()
        ->and($click->buttonMask())->toBe(2)
        ->and($click->numberOfClicksRequired())->toBe(2);

    $click->setEnabled(true);
    $click->setButtonMask(0x3);

    expect($click->isEnabled())->toBeTrue()
        ->and($click->buttonMask())->toBe(3);
});

it('is added to a view, listed there, and removed', function (): void {
    $first = NSClickGestureRecognizer::initWithTargetAction(null, null);
    $second = NSClickGestureRecognizer::initWithTargetAction(null, null);

    expect($this->view->gestureRecognizers())->toBe([]);

    $this->view->addGestureRecognizer($first);
    $this->view->addGestureRecognizer($second);

    expect($this->view->gestureRecognizers())->toBe([$first, $second])
        ->and($first->view())->toBe($this->view);

    $this->view->removeGestureRecognizer($first);

    expect($this->view->gestureRecognizers())->toBe([$second])
        ->and($first->view())->toBeNull();
});

it('fires its target on a left click on its view, with the click\'s location while it acts', function (): void {
    $senders = [];
    $seen = [];
    $view = $this->view;
    $target = new ObjCTarget(function (?NSObject $sender) use (&$senders, &$seen, $view): void {
        $senders[] = $sender;
        $location = $sender->locationInView($view);
        $seen[] = [$location->x, $location->y, $sender->state()];
    });
    $click = NSClickGestureRecognizer::initWithTargetAction($target, ObjCTarget::ACTION);
    $this->view->addGestureRecognizer($click);

    postClick($this->app, $this->window, new NSPoint(120.0, 80.0));
    pumpUntil($this->app, function () use (&$senders): bool {
        return $senders !== [];
    });

    // Once the action has run, the recognizer is reset to POSSIBLE. AppKit converts the click's
    // location through the window's place on the screen, so it comes back to within a rounding
    // step of where it was posted (119.99999999999997 for 120.0 on macOS 26), not always to the bit.
    expect($senders)->toBe([$click])
        ->and($seen)->toHaveCount(1)
        ->and($seen[0][0])->toEqualWithDelta(120.0, 0.001)
        ->and($seen[0][1])->toEqualWithDelta(80.0, 0.001)
        ->and($seen[0][2])->toBe(NSGestureRecognizerState::ENDED)
        ->and($click->state())->toBe(NSGestureRecognizerState::POSSIBLE);
});

it('does not fire while disabled', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    $click = NSClickGestureRecognizer::initWithTargetAction($target, ObjCTarget::ACTION);
    $click->setEnabled(false);
    $this->view->addGestureRecognizer($click);

    postClick($this->app, $this->window, new NSPoint(120.0, 80.0));
    pumpQueued($this->app);

    expect($hits)->toBe(0);
});

/**
 * A click recognizer on the window's view and a button inside it; a click posted on the button.
 *
 * @return array{int, int} [recognizer actions, button actions]
 */
function clickOnButton(object $test, bool $delays): array
{
    $recognized = 0;
    $pressed = 0;
    $recognizerTarget = new ObjCTarget(function () use (&$recognized): void {
        $recognized++;
    });
    $buttonTarget = new ObjCTarget(function () use (&$pressed): void {
        $pressed++;
    });
    $click = NSClickGestureRecognizer::initWithTargetAction($recognizerTarget, ObjCTarget::ACTION);
    $click->setDelaysPrimaryMouseButtonEvents($delays);
    $test->view->addGestureRecognizer($click);
    $button = NSButton::buttonWithTitleTargetAction('Press', $buttonTarget, ObjCTarget::ACTION);
    $button->setFrame(new NSRect(20.0, 20.0, 100.0, 32.0));
    $test->view->addSubview($button);
    pumpQueued($test->app);

    $point = new NSPoint(70.0, 36.0);
    expect($test->view->hitTest($point))->toBe($button)
        ->and($click->delaysPrimaryMouseButtonEvents())->toBe($delays);

    postClick($test->app, $test->window, $point);
    pumpUntil($test->app, function () use (&$pressed, &$recognized): bool {
        return $pressed + $recognized > 0;
    });
    pumpQueued($test->app);

    return [$recognized, $pressed];
}

it('delays the left press for the view under it, as AppKit sets a click recognizer up', function (): void {
    $click = NSClickGestureRecognizer::initWithTargetAction(null, null);

    expect($click->delaysPrimaryMouseButtonEvents())->toBeTrue();

    $click->setDelaysPrimaryMouseButtonEvents(false);

    expect($click->delaysPrimaryMouseButtonEvents())->toBeFalse();
});

// Which of the two acts on a click is AppKit's decision, and each macOS has made it differently:
// with the press delayed the recognizer acts on 15 and 26 and the button on 27; with it not
// delayed the button acts on 15 and 27 and the recognizer on 26. The click reaches PHP once.
it('delivers a click on a button inside its view to one of them, once, while the recognizer delays the press', function (): void {
    expect(array_sum(clickOnButton($this, true)))->toBe(1);
});

it('delivers a click on a button inside its view to one of them, once, when the recognizer does not delay the press', function (): void {
    expect(array_sum(clickOnButton($this, false)))->toBe(1);
});
