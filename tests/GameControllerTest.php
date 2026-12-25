<?php

declare(strict_types=1);

/*
 * GameController.framework. The pads are snapshot controllers the framework makes itself
 * (controllerWithExtendedGamepad, controllerWithMicroGamepad), whose elements take the values
 * the tests set: no hardware is read.
 */

it('keeps the GameController class hierarchy', function (): void {
    expect(get_parent_class(GCController::class))->toBe(NSObject::class)
        ->and(get_parent_class(GCExtendedGamepad::class))->toBe(GCPhysicalInputProfile::class)
        ->and(get_parent_class(GCMicroGamepad::class))->toBe(GCPhysicalInputProfile::class)
        ->and(get_parent_class(GCPhysicalInputProfile::class))->toBe(NSObject::class)
        ->and(get_parent_class(GCControllerButtonInput::class))->toBe(GCControllerElement::class)
        ->and(get_parent_class(GCControllerAxisInput::class))->toBe(GCControllerElement::class)
        ->and(get_parent_class(GCControllerDirectionPad::class))->toBe(GCControllerElement::class)
        ->and(get_parent_class(GCControllerElement::class))->toBe(NSObject::class);
});

it('lists the connected controllers as GCController objects', function (): void {
    CFRunLoop::runInMode(kCFRunLoopDefaultMode, 0.2, false);
    $controllers = GCController::controllers();

    expect($controllers)->toBeArray()->toBeList();
    foreach ($controllers as $controller) {
        expect($controller)->toBeInstanceOf(GCController::class);
    }
});

it('reads and sets whether background events are wanted', function (): void {
    $before = GCController::shouldMonitorBackgroundEvents();
    GCController::setShouldMonitorBackgroundEvents(! $before);
    $flipped = GCController::shouldMonitorBackgroundEvents();
    GCController::setShouldMonitorBackgroundEvents($before);

    // macOS 15.4.x keeps it false whatever is set (Apple forum 780929); elsewhere it flips.
    expect($before)->toBeBool()
        ->and($flipped)->toBeBool()
        ->and(GCController::shouldMonitorBackgroundEvents())->toBe($before);
});

it('starts and stops wireless discovery with a completion handler or none', function (): void {
    // macOS 15.4.1 never calls the handler, on stop or after 40 s, with or without an
    // NSApplication (measured with a native probe): it is held, and never called in the start.
    $ended = 0;
    GCController::startWirelessControllerDiscoveryWithCompletionHandler(function () use (&$ended): void {
        $ended++;
    });
    $during = $ended;
    GCController::stopWirelessControllerDiscovery();
    CFRunLoop::runInMode(kCFRunLoopDefaultMode, 0.2, false);
    GCController::startWirelessControllerDiscoveryWithCompletionHandler(null);
    GCController::stopWirelessControllerDiscovery();

    expect($during)->toBe(0)
        ->and(fn () => GCController::startWirelessControllerDiscoveryWithCompletionHandler('strlen'))->toThrow(TypeError::class);
});

it('names the connect notifications and numbers player indexes as GameController does', function (): void {
    expect([GCControllerDidConnectNotification, GCControllerDidDisconnectNotification])
        ->toBe(['GCControllerDidConnectNotification', 'GCControllerDidDisconnectNotification'])
        ->and(array_map(fn (GCControllerPlayerIndex $i): int => $i->value, GCControllerPlayerIndex::cases()))->toBe([-1, 0, 1, 2, 3]);
});

it('makes a controller with an extended gamepad and no hardware: at rest, and not among the connected ones', function (): void {
    $controller = GCController::controllerWithExtendedGamepad();
    $pad = $controller->extendedGamepad();
    $connected = array_map(fn (GCController $listed): int => $listed->pointer(), GCController::controllers());

    expect($controller)->toBeInstanceOf(GCController::class)
        ->and($controller->vendorName())->toBeString()
        ->and($pad)->toBeInstanceOf(GCExtendedGamepad::class)
        ->and($controller->extendedGamepad())->toBe($pad)
        ->and([$pad->buttonA()->value(), $pad->buttonA()->isPressed()])->toBe([0.0, false])
        ->and($pad->rightTrigger()->value())->toBe(0.0)
        ->and($pad->leftThumbstick()->xAxis()->value())->toBe(0.0)
        ->and($connected)->not->toContain($controller->pointer());
});

it('reaches every element of an extended gamepad', function (): void {
    $controller = GCController::controllerWithExtendedGamepad();
    $pad = $controller->extendedGamepad();

    foreach ([$pad->buttonA(), $pad->buttonB(), $pad->buttonX(), $pad->buttonY(), $pad->leftShoulder(), $pad->rightShoulder(), $pad->leftTrigger(), $pad->rightTrigger(), $pad->buttonMenu()] as $button) {
        expect($button)->toBeInstanceOf(GCControllerButtonInput::class);
    }
    foreach ([$pad->buttonOptions(), $pad->buttonHome(), $pad->leftThumbstickButton(), $pad->rightThumbstickButton()] as $optional) {
        expect(is_null($optional) || $optional instanceof GCControllerButtonInput)->toBeTrue();
    }
    foreach ([$pad->dpad(), $pad->leftThumbstick(), $pad->rightThumbstick()] as $direction) {
        expect($direction)->toBeInstanceOf(GCControllerDirectionPad::class)
            ->and($direction->xAxis())->toBeInstanceOf(GCControllerAxisInput::class)
            ->and($direction->yAxis())->toBeInstanceOf(GCControllerAxisInput::class);
        foreach ([$direction->up(), $direction->down(), $direction->left(), $direction->right()] as $button) {
            expect($button)->toBeInstanceOf(GCControllerButtonInput::class);
        }
    }
});

it('sets a button, a trigger and a stick axis on a snapshot pad and reads them back', function (): void {
    $controller = GCController::controllerWithExtendedGamepad();
    $pad = $controller->extendedGamepad();

    $pad->buttonA()->setValue(1.0);
    $pad->rightTrigger()->setValue(0.25);
    $pad->leftThumbstick()->xAxis()->setValue(-0.5);

    expect([$pad->buttonA()->value(), $pad->buttonA()->isPressed()])->toBe([1.0, true])
        ->and($pad->rightTrigger()->value())->toBe(0.25)
        ->and($pad->leftThumbstick()->xAxis()->value())->toBe(-0.5)
        ->and($pad->leftThumbstick()->left()->value())->toBe(0.5)
        ->and([$pad->buttonB()->value(), $pad->buttonB()->isPressed()])->toBe([0.0, false]);

    $pad->buttonA()->setValue(0.0);
    expect($pad->buttonA()->isPressed())->toBeFalse();
});

it('sets a direction pad by its two axes, and its four buttons follow', function (): void {
    $controller = GCController::controllerWithExtendedGamepad();
    $dpad = $controller->extendedGamepad()->dpad();

    $dpad->setValueForXAxisYAxis(-1.0, 1.0);
    expect([$dpad->xAxis()->value(), $dpad->yAxis()->value()])->toBe([-1.0, 1.0])
        ->and([$dpad->up()->isPressed(), $dpad->left()->isPressed()])->toBe([true, true])
        ->and([$dpad->down()->isPressed(), $dpad->right()->isPressed()])->toBe([false, false]);

    $dpad->setValueForXAxisYAxis(0.5, -0.25);
    expect([$dpad->right()->value(), $dpad->down()->value()])->toBe([0.5, 0.25])
        ->and([$dpad->left()->value(), $dpad->up()->value()])->toBe([0.0, 0.0]);
});

it('makes a controller with a micro gamepad and no extended one', function (): void {
    $controller = GCController::controllerWithMicroGamepad();
    $micro = $controller->microGamepad();

    expect($controller->extendedGamepad())->toBeNull()
        ->and($micro)->toBeInstanceOf(GCMicroGamepad::class)
        ->and($micro->buttonX())->toBeInstanceOf(GCControllerButtonInput::class)
        ->and($micro->buttonMenu())->toBeInstanceOf(GCControllerButtonInput::class)
        ->and($micro->dpad())->toBeInstanceOf(GCControllerDirectionPad::class);

    $micro->buttonA()->setValue(1.0);
    expect($micro->buttonA()->isPressed())->toBeTrue();
});

it('sets a controller\'s player index and reads it back', function (): void {
    $controller = GCController::controllerWithExtendedGamepad();
    $before = $controller->playerIndex();

    $controller->setPlayerIndex(GCControllerPlayerIndex::INDEX_2);
    expect($controller->playerIndex())->toBe(GCControllerPlayerIndex::INDEX_2);

    $controller->setPlayerIndex($before);
    expect($controller->playerIndex())->toBe($before);
});
