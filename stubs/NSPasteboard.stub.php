<?php

/** @generate-class-entries */

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) NSPasteboardTypeString)
 */
const NSPasteboardTypeString = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) NSPasteboardTypeFileURL)
 */
const NSPasteboardTypeFileURL = UNKNOWN;

/**
 * @var string
 * @cvalue appkit_cfstring_constant((CFStringRef) NSPasteboardURLReadingFileURLsOnlyKey)
 */
const NSPasteboardURLReadingFileURLsOnlyKey = UNKNOWN;

/**
 * @not-serializable
 */
class NSPasteboard extends NSObject
{
    public static function generalPasteboard(): NSPasteboard {}

    /** A new pasteboard no other has the name of; releaseGlobally() gives it back. */
    public static function pasteboardWithUniqueName(): NSPasteboard {}

    /** Frees the pasteboard's contents in the pasteboard server, for every app. */
    public function releaseGlobally(): void {}

    /** @param NSObject[] $objects each of a class that writes to a pasteboard: NSURL, NSString, NSAttributedString, NSColor, NSImage */
    public function writeObjects(array $objects): bool {}

    /**
     * One object per item that one of the classes can read, in the items' order; null when AppKit
     * cannot read them.
     *
     * @param string[] $classArray class names ('NSURL'); entries that are not strings are skipped, and
     *                             a name no class has raises AppKitException (NSInvalidArgumentException)
     * @param array|null $options values by reading option, such as NSPasteboardURLReadingFileURLsOnlyKey => true
     * @return list<NSObject|string>|null an NSString as a string
     */
    public function readObjectsForClassesOptions(array $classArray, ?array $options): ?array {}

    /** Empties the pasteboard and returns its new change count. */
    public function clearContents(): int {}

    public function setStringForType(string $string, string $dataType): bool {}

    public function stringForType(string $dataType): ?string {}

    /** The first of $types the pasteboard holds, or null. Entries that are not strings are skipped. */
    public function availableTypeFromArray(array $types): ?string {}

    /** Grows each time the pasteboard's owner changes, from this or any other app. */
    public function changeCount(): int {}
}
