<?php

/** @generate-class-entries */

/**
 * @not-serializable
 */
class NSIndexSet extends NSObject
{
    public static function indexSetWithIndex(int $index): static {}

    /** NSNotFound when the set is empty */
    public function firstIndex(): int {}

    public function count(): int {}

    /** NSNotFound when the set holds none greater */
    public function indexGreaterThanIndex(int $value): int {}
}

/**
 * Made with NSIndexSet::indexSetWithIndex().
 *
 * @not-serializable
 */
class NSMutableIndexSet extends NSIndexSet
{
    public function addIndex(int $value): void {}
}

/**
 * @not-serializable
 */
class NSTableColumn extends NSObject
{
    /** @cvalue NSTableColumnNoResizing */
    public const int RESIZING_MASK_NONE = UNKNOWN;
    /** @cvalue NSTableColumnAutoresizingMask */
    public const int RESIZING_MASK_AUTORESIZING = UNKNOWN;
    /** @cvalue NSTableColumnUserResizingMask */
    public const int RESIZING_MASK_USER_RESIZING = UNKNOWN;

    public static function initWithIdentifier(string $identifier): static {}

    public function identifier(): string {}

    public function title(): string {}

    public function setTitle(string $title): void {}

    public function width(): float {}

    public function setWidth(float $width): void {}

    public function setResizingMask(int $mask): void {}
}

/**
 * @not-serializable
 */
class NSTableHeaderView extends NSView
{
}

/**
 * Made with NSView::initWithFrame(). Hands the row's background style on to the controls it holds.
 *
 * @not-serializable
 */
class NSTableCellView extends NSView
{
}

/**
 * @not-serializable
 */
class NSTableView extends NSControl
{
    /** @cvalue NSTableViewAnimationEffectNone */
    public const int ANIMATION_EFFECT_NONE = UNKNOWN;
    /** @cvalue NSTableViewAnimationEffectFade */
    public const int ANIMATION_EFFECT_FADE = UNKNOWN;
    /** @cvalue NSTableViewAnimationEffectGap */
    public const int ANIMATION_EFFECT_GAP = UNKNOWN;
    /** @cvalue NSTableViewAnimationSlideUp */
    public const int ANIMATION_SLIDE_UP = UNKNOWN;
    /** @cvalue NSTableViewAnimationSlideDown */
    public const int ANIMATION_SLIDE_DOWN = UNKNOWN;
    /** @cvalue NSTableViewAnimationSlideLeft */
    public const int ANIMATION_SLIDE_LEFT = UNKNOWN;
    /** @cvalue NSTableViewAnimationSlideRight */
    public const int ANIMATION_SLIDE_RIGHT = UNKNOWN;

    public function rowHeight(): float {}

    public function setRowHeight(float $rowHeight): void {}

    public function makeViewWithIdentifierOwner(string $identifier, ?NSObject $owner): ?NSView {}

    /** $animationOptions: NSTableView::ANIMATION_* combined with |. */
    public function insertRowsAtIndexesWithAnimation(NSIndexSet $indexes, int $animationOptions): void {}

    /** $animationOptions: NSTableView::ANIMATION_* combined with |. */
    public function removeRowsAtIndexesWithAnimation(NSIndexSet $indexes, int $animationOptions): void {}

    public function reloadDataForRowIndexesColumnIndexes(NSIndexSet $rowIndexes, NSIndexSet $columnIndexes): void {}

    public function noteNumberOfRowsChanged(): void {}

    public function addTableColumn(NSTableColumn $column): void {}

    public function removeTableColumn(NSTableColumn $column): void {}

    /** @return NSTableColumn[] */
    public function tableColumns(): array {}

    public function dataSource(): ?NSObject {}

    public function setDataSource(?NSObject $dataSource): void {}

    public function delegate(): ?NSObject {}

    public function setDelegate(?NSObject $delegate): void {}

    public function reloadData(): void {}

    public function numberOfRows(): int {}

    /** -1 when nothing is selected */
    public function selectedRow(): int {}

    public function selectedRowIndexes(): NSIndexSet {}

    /** What a person may select; selectRowIndexesByExtendingSelection() selects several rows either way. */
    public function setAllowsMultipleSelection(bool $allowsMultipleSelection): void {}

    public function selectRowIndexesByExtendingSelection(NSIndexSet $indexes, bool $extend): void {}

    public function deselectAll(?NSObject $sender): void {}

    public function setAllowsEmptySelection(bool $allows): void {}

    public function setUsesAlternatingRowBackgroundColors(bool $uses): void {}

    public function backgroundColor(): NSColor {}

    public function setBackgroundColor(NSColor $color): void {}

    public function headerView(): ?NSTableHeaderView {}

    public function setHeaderView(?NSTableHeaderView $header): void {}

    /** The cell a cell-based table draws at (column, row), with its object value set. */
    public function preparedCellAtColumnRow(int $column, int $row): ?NSCell {}

    /** The view a view-based table shows at (column, row); null when none exists and $makeIfNecessary is false. */
    public function viewAtColumnRowMakeIfNecessary(int $column, int $row, bool $makeIfNecessary): ?NSView {}

    /** The selector sent to the target on a double click, as a string; null when none is set. */
    public function doubleAction(): ?string {}

    public function setDoubleAction(?string $doubleAction): void {}

    /** The row of the click that sent the action; -1 outside an action. */
    public function clickedRow(): int {}

    public function scrollRowToVisible(int $row): void {}

    /** The row holding $view; -1 when it is not in one. */
    public function rowForView(NSView $view): int {}
}

/**
 * Made with initWithFrame(). Items are whatever objects the data source returns; the outline view
 * neither copies nor retains them.
 *
 * @not-serializable
 */
class NSOutlineView extends NSTableView
{
    public function outlineTableColumn(): ?NSTableColumn {}

    public function setOutlineTableColumn(?NSTableColumn $outlineTableColumn): void {}

    public function expandItem(?NSObject $item): void {}

    public function collapseItem(?NSObject $item): void {}

    public function isItemExpanded(?NSObject $item): bool {}

    public function itemAtRow(int $row): ?NSObject {}

    /** -1 when the item is not shown */
    public function rowForItem(?NSObject $item): int {}

    public function reloadItemReloadChildren(?NSObject $item, bool $reloadChildren): void {}

    public function indentationPerLevel(): float {}

    public function setIndentationPerLevel(float $indentationPerLevel): void {}
}

/**
 * @not-serializable
 */
class NSCell extends NSObject
{
    /** NSString → string, NSNumber → int/float/bool, NSNull/nil → null, other objects boxed */
    public function objectValue(): mixed {}

    /** Whether the cell's control sends its action as editing ends, by any means, and not on Return alone. */
    public function sendsActionOnEndEditing(): bool {}

    public function setSendsActionOnEndEditing(bool $sendsActionOnEndEditing): void {}

    /** startTrackingAt:inView: — the points are in $controlView's coordinates; false when the cell does not track from there. */
    public function startTrackingAtInView(NSPoint $startPoint, NSView $controlView): bool {}

    /** continueTracking:at:inView: — false when the cell stops tracking. The cell does not send the control's action. */
    public function continueTrackingAtInView(NSPoint $lastPoint, NSPoint $currentPoint, NSView $controlView): bool {}

    /** stopTracking:at:inView:mouseIsUp: */
    public function stopTrackingAtInViewMouseIsUp(NSPoint $lastPoint, NSPoint $stopPoint, NSView $controlView, bool $flag): void {}
}
