<?php

/** @generate-class-entries */

/** NS_OPTIONS: combine the values with |. EVERY is NSUIntegerMax, every bit set: -1 as a PHP int. */
enum NSDragOperation: int
{
    case NONE = 0;
    case COPY = 1;
    case LINK = 2;
    case GENERIC = 4;
    case PRIVATE = 8;
    case MOVE = 16;
    case DELETE = 32;
    case EVERY = -1;
}

/**
 * The sender of a drag destination's messages: an object of a private class that conforms to the
 * NSDraggingInfo protocol. AppKit hands one to an ObjCDelegate for 'NSDraggingDestination'; it
 * describes the drag only while that message is being answered.
 *
 * @not-serializable
 */
class NSDraggingInfo extends NSObject
{
    /** NSDragOperation bits: what the source allows, narrowed by the modifier keys held. */
    public function draggingSourceOperationMask(): int {}

    /** The pointer, in the base coordinates of the destination's window. */
    public function draggingLocation(): NSPoint {}

    public function draggingPasteboard(): NSPasteboard {}

    /** The count the drag's badge shows, when the destination takes only some of the items. */
    public function setNumberOfValidItemsForDrop(int $numberOfValidItemsForDrop): void {}
}
