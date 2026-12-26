<?php

declare(strict_types=1);

/*
 * What a drop destination needs: the types a view or a window is registered for, and the
 * file URLs on a pasteboard. Each pasteboard here is a private one, never the user's.
 * AppKit makes an NSDraggingInfo only while a person drags, so no test holds one.
 */

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
});

it('registers a view for dragged types, reports them and takes them off again', function (): void {
    $view = NSView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 50.0));
    expect($view->registeredDraggedTypes())->toBe([]);

    $view->registerForDraggedTypes([NSPasteboardTypeFileURL, NSPasteboardTypeString]);
    expect($view->registeredDraggedTypes())->toEqualCanonicalizing([NSPasteboardTypeFileURL, NSPasteboardTypeString]);

    $view->unregisterDraggedTypes();
    expect($view->registeredDraggedTypes())->toBe([]);
});

it('registers a window apart from its content view\'s own types', function (): void {
    $window = newWindow();
    try {
        // NSWindow declares no getter for its types: what shows here is that both calls are taken and the view keeps its own.
        $view = $window->contentView();
        $view->registerForDraggedTypes([NSPasteboardTypeString]);

        $window->registerForDraggedTypes([NSPasteboardTypeFileURL]);
        expect($view->registeredDraggedTypes())->toBe([NSPasteboardTypeString]);

        $window->unregisterDraggedTypes();
        expect($view->registeredDraggedTypes())->toBe([NSPasteboardTypeString]);
    } finally {
        $window->close();
    }
});

it('reads the file URLs on a pasteboard in the order written, leaving a web address out', function (): void {
    $board = NSPasteboard::pasteboardWithUniqueName();
    try {
        $board->clearContents();
        $written = $board->writeObjects([
            NSURL::fileURLWithPath('/tmp/first file.txt'),
            NSURL::URLWithString('https://example.com/'),
            NSURL::fileURLWithPath('/tmp/second.txt'),
        ]);
        $files = $board->readObjectsForClassesOptions(['NSURL'], [NSPasteboardURLReadingFileURLsOnlyKey => true]);
        $all = $board->readObjectsForClassesOptions(['NSURL'], null);

        expect($written)->toBeTrue()
            ->and($files)->toHaveCount(2)
            ->and($files[0])->toBeInstanceOf(NSURL::class)
            ->and(array_map(static fn (NSURL $url): ?string => $url->path(), $files))->toBe(['/tmp/first file.txt', '/tmp/second.txt'])
            ->and($all)->toHaveCount(3);
    } finally {
        $board->releaseGlobally();
    }
});

it('reads no file URL from a pasteboard that holds only text', function (): void {
    $board = NSPasteboard::pasteboardWithUniqueName();
    try {
        $board->clearContents();
        $board->setStringForType('only text', NSPasteboardTypeString);

        expect($board->readObjectsForClassesOptions(['NSURL'], [NSPasteboardURLReadingFileURLsOnlyKey => true]))->toBe([])
            ->and($board->readObjectsForClassesOptions(['NSString'], null))->toBe(['only text']);
    } finally {
        $board->releaseGlobally();
    }
});

it('answers null for a class the pasteboard cannot read, and raises for a name no class has', function (): void {
    $board = NSPasteboard::pasteboardWithUniqueName();
    try {
        $board->clearContents();
        $board->setStringForType('x', NSPasteboardTypeString);

        expect($board->readObjectsForClassesOptions(['NSView'], null))->toBeNull()
            ->and(fn () => $board->readObjectsForClassesOptions(['NoSuchClass'], null))->toThrow(AppKitException::class, 'NSInvalidArgumentException');
    } finally {
        $board->releaseGlobally();
    }
});

it('makes a pasteboard of its own each time, and drops its contents when released', function (): void {
    $first = NSPasteboard::pasteboardWithUniqueName();
    $second = NSPasteboard::pasteboardWithUniqueName();
    $first->clearContents();
    $second->clearContents();
    $first->setStringForType('first', NSPasteboardTypeString);

    expect($second->stringForType(NSPasteboardTypeString))->toBeNull()
        ->and($first->stringForType(NSPasteboardTypeString))->toBe('first');

    $first->releaseGlobally();
    $second->releaseGlobally();
    expect($first->stringForType(NSPasteboardTypeString))->toBeNull();
});

it('carries the SDK\'s drag operations', function (): void {
    expect(array_column(NSDragOperation::cases(), 'value', 'name'))->toBe([
        'NONE' => 0, 'COPY' => 1, 'LINK' => 2, 'GENERIC' => 4, 'PRIVATE' => 8, 'MOVE' => 16, 'DELETE' => 32, 'EVERY' => -1,
    ]);
});
