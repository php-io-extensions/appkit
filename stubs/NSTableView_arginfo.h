/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 2fa766504cde73efeb47c11ef1b434690ac10456 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSIndexSet_indexSetWithIndex, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSIndexSet_firstIndex, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSIndexSet_count arginfo_class_NSIndexSet_firstIndex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSIndexSet_indexGreaterThanIndex, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSMutableIndexSet_addIndex, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_initWithIdentifier, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, identifier, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_identifier, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableColumn_title arginfo_class_NSTableColumn_identifier

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_setTitle, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, title, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_width, 0, 0, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_setWidth, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableColumn_setResizingMask, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, mask, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_rowHeight arginfo_class_NSTableColumn_width

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setRowHeight, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, rowHeight, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_makeViewWithIdentifierOwner, 0, 2, NSView, 1)
	ZEND_ARG_TYPE_INFO(0, identifier, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, owner, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_insertRowsAtIndexesWithAnimation, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, indexes, NSIndexSet, 0)
	ZEND_ARG_TYPE_INFO(0, animationOptions, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_removeRowsAtIndexesWithAnimation arginfo_class_NSTableView_insertRowsAtIndexesWithAnimation

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_reloadDataForRowIndexesColumnIndexes, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rowIndexes, NSIndexSet, 0)
	ZEND_ARG_OBJ_INFO(0, columnIndexes, NSIndexSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_noteNumberOfRowsChanged, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_addTableColumn, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, column, NSTableColumn, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_removeTableColumn arginfo_class_NSTableView_addTableColumn

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_tableColumns, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_dataSource, 0, 0, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setDataSource, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dataSource, NSObject, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_delegate arginfo_class_NSTableView_dataSource

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setDelegate, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, delegate, NSObject, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_reloadData arginfo_class_NSTableView_noteNumberOfRowsChanged

#define arginfo_class_NSTableView_numberOfRows arginfo_class_NSIndexSet_firstIndex

#define arginfo_class_NSTableView_selectedRow arginfo_class_NSIndexSet_firstIndex

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_selectedRowIndexes, 0, 0, NSIndexSet, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setAllowsMultipleSelection, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, allowsMultipleSelection, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_selectRowIndexesByExtendingSelection, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, indexes, NSIndexSet, 0)
	ZEND_ARG_TYPE_INFO(0, extend, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_deselectAll, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, sender, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setAllowsEmptySelection, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, allows, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setUsesAlternatingRowBackgroundColors, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, uses, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_backgroundColor, 0, 0, NSColor, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setBackgroundColor, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, color, NSColor, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_headerView, 0, 0, NSTableHeaderView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setHeaderView, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, header, NSTableHeaderView, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_preparedCellAtColumnRow, 0, 2, NSCell, 1)
	ZEND_ARG_TYPE_INFO(0, column, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSTableView_viewAtColumnRowMakeIfNecessary, 0, 3, NSView, 1)
	ZEND_ARG_TYPE_INFO(0, column, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, makeIfNecessary, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_doubleAction, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_setDoubleAction, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, doubleAction, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSTableView_clickedRow arginfo_class_NSIndexSet_firstIndex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_scrollRowToVisible, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSTableView_rowForView, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, view, NSView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSOutlineView_outlineTableColumn, 0, 0, NSTableColumn, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_setOutlineTableColumn, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, outlineTableColumn, NSTableColumn, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_expandItem, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, item, NSObject, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_NSOutlineView_collapseItem arginfo_class_NSOutlineView_expandItem

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_isItemExpanded, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, item, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSOutlineView_itemAtRow, 0, 1, NSObject, 1)
	ZEND_ARG_TYPE_INFO(0, row, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_rowForItem, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, item, NSObject, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_reloadItemReloadChildren, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, item, NSObject, 1)
	ZEND_ARG_TYPE_INFO(0, reloadChildren, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSOutlineView_indentationPerLevel arginfo_class_NSTableColumn_width

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSOutlineView_setIndentationPerLevel, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, indentationPerLevel, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_objectValue, 0, 0, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_sendsActionOnEndEditing, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_setSendsActionOnEndEditing, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, sendsActionOnEndEditing, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_startTrackingAtInView, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, startPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, controlView, NSView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_continueTrackingAtInView, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, lastPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, currentPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, controlView, NSView, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSCell_stopTrackingAtInViewMouseIsUp, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, lastPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, stopPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, controlView, NSView, 0)
	ZEND_ARG_TYPE_INFO(0, flag, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_METHOD(NSIndexSet, indexSetWithIndex);
ZEND_METHOD(NSIndexSet, firstIndex);
ZEND_METHOD(NSIndexSet, count);
ZEND_METHOD(NSIndexSet, indexGreaterThanIndex);
ZEND_METHOD(NSMutableIndexSet, addIndex);
ZEND_METHOD(NSTableColumn, initWithIdentifier);
ZEND_METHOD(NSTableColumn, identifier);
ZEND_METHOD(NSTableColumn, title);
ZEND_METHOD(NSTableColumn, setTitle);
ZEND_METHOD(NSTableColumn, width);
ZEND_METHOD(NSTableColumn, setWidth);
ZEND_METHOD(NSTableColumn, setResizingMask);
ZEND_METHOD(NSTableView, rowHeight);
ZEND_METHOD(NSTableView, setRowHeight);
ZEND_METHOD(NSTableView, makeViewWithIdentifierOwner);
ZEND_METHOD(NSTableView, insertRowsAtIndexesWithAnimation);
ZEND_METHOD(NSTableView, removeRowsAtIndexesWithAnimation);
ZEND_METHOD(NSTableView, reloadDataForRowIndexesColumnIndexes);
ZEND_METHOD(NSTableView, noteNumberOfRowsChanged);
ZEND_METHOD(NSTableView, addTableColumn);
ZEND_METHOD(NSTableView, removeTableColumn);
ZEND_METHOD(NSTableView, tableColumns);
ZEND_METHOD(NSTableView, dataSource);
ZEND_METHOD(NSTableView, setDataSource);
ZEND_METHOD(NSTableView, delegate);
ZEND_METHOD(NSTableView, setDelegate);
ZEND_METHOD(NSTableView, reloadData);
ZEND_METHOD(NSTableView, numberOfRows);
ZEND_METHOD(NSTableView, selectedRow);
ZEND_METHOD(NSTableView, selectedRowIndexes);
ZEND_METHOD(NSTableView, setAllowsMultipleSelection);
ZEND_METHOD(NSTableView, selectRowIndexesByExtendingSelection);
ZEND_METHOD(NSTableView, deselectAll);
ZEND_METHOD(NSTableView, setAllowsEmptySelection);
ZEND_METHOD(NSTableView, setUsesAlternatingRowBackgroundColors);
ZEND_METHOD(NSTableView, backgroundColor);
ZEND_METHOD(NSTableView, setBackgroundColor);
ZEND_METHOD(NSTableView, headerView);
ZEND_METHOD(NSTableView, setHeaderView);
ZEND_METHOD(NSTableView, preparedCellAtColumnRow);
ZEND_METHOD(NSTableView, viewAtColumnRowMakeIfNecessary);
ZEND_METHOD(NSTableView, doubleAction);
ZEND_METHOD(NSTableView, setDoubleAction);
ZEND_METHOD(NSTableView, clickedRow);
ZEND_METHOD(NSTableView, scrollRowToVisible);
ZEND_METHOD(NSTableView, rowForView);
ZEND_METHOD(NSOutlineView, outlineTableColumn);
ZEND_METHOD(NSOutlineView, setOutlineTableColumn);
ZEND_METHOD(NSOutlineView, expandItem);
ZEND_METHOD(NSOutlineView, collapseItem);
ZEND_METHOD(NSOutlineView, isItemExpanded);
ZEND_METHOD(NSOutlineView, itemAtRow);
ZEND_METHOD(NSOutlineView, rowForItem);
ZEND_METHOD(NSOutlineView, reloadItemReloadChildren);
ZEND_METHOD(NSOutlineView, indentationPerLevel);
ZEND_METHOD(NSOutlineView, setIndentationPerLevel);
ZEND_METHOD(NSCell, objectValue);
ZEND_METHOD(NSCell, sendsActionOnEndEditing);
ZEND_METHOD(NSCell, setSendsActionOnEndEditing);
ZEND_METHOD(NSCell, startTrackingAtInView);
ZEND_METHOD(NSCell, continueTrackingAtInView);
ZEND_METHOD(NSCell, stopTrackingAtInViewMouseIsUp);

static const zend_function_entry class_NSIndexSet_methods[] = {
	ZEND_ME(NSIndexSet, indexSetWithIndex, arginfo_class_NSIndexSet_indexSetWithIndex, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSIndexSet, firstIndex, arginfo_class_NSIndexSet_firstIndex, ZEND_ACC_PUBLIC)
	ZEND_ME(NSIndexSet, count, arginfo_class_NSIndexSet_count, ZEND_ACC_PUBLIC)
	ZEND_ME(NSIndexSet, indexGreaterThanIndex, arginfo_class_NSIndexSet_indexGreaterThanIndex, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSMutableIndexSet_methods[] = {
	ZEND_ME(NSMutableIndexSet, addIndex, arginfo_class_NSMutableIndexSet_addIndex, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSTableColumn_methods[] = {
	ZEND_ME(NSTableColumn, initWithIdentifier, arginfo_class_NSTableColumn_initWithIdentifier, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(NSTableColumn, identifier, arginfo_class_NSTableColumn_identifier, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableColumn, title, arginfo_class_NSTableColumn_title, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableColumn, setTitle, arginfo_class_NSTableColumn_setTitle, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableColumn, width, arginfo_class_NSTableColumn_width, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableColumn, setWidth, arginfo_class_NSTableColumn_setWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableColumn, setResizingMask, arginfo_class_NSTableColumn_setResizingMask, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSTableView_methods[] = {
	ZEND_ME(NSTableView, rowHeight, arginfo_class_NSTableView_rowHeight, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setRowHeight, arginfo_class_NSTableView_setRowHeight, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, makeViewWithIdentifierOwner, arginfo_class_NSTableView_makeViewWithIdentifierOwner, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, insertRowsAtIndexesWithAnimation, arginfo_class_NSTableView_insertRowsAtIndexesWithAnimation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, removeRowsAtIndexesWithAnimation, arginfo_class_NSTableView_removeRowsAtIndexesWithAnimation, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, reloadDataForRowIndexesColumnIndexes, arginfo_class_NSTableView_reloadDataForRowIndexesColumnIndexes, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, noteNumberOfRowsChanged, arginfo_class_NSTableView_noteNumberOfRowsChanged, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, addTableColumn, arginfo_class_NSTableView_addTableColumn, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, removeTableColumn, arginfo_class_NSTableView_removeTableColumn, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, tableColumns, arginfo_class_NSTableView_tableColumns, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, dataSource, arginfo_class_NSTableView_dataSource, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setDataSource, arginfo_class_NSTableView_setDataSource, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, delegate, arginfo_class_NSTableView_delegate, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setDelegate, arginfo_class_NSTableView_setDelegate, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, reloadData, arginfo_class_NSTableView_reloadData, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, numberOfRows, arginfo_class_NSTableView_numberOfRows, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, selectedRow, arginfo_class_NSTableView_selectedRow, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, selectedRowIndexes, arginfo_class_NSTableView_selectedRowIndexes, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setAllowsMultipleSelection, arginfo_class_NSTableView_setAllowsMultipleSelection, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, selectRowIndexesByExtendingSelection, arginfo_class_NSTableView_selectRowIndexesByExtendingSelection, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, deselectAll, arginfo_class_NSTableView_deselectAll, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setAllowsEmptySelection, arginfo_class_NSTableView_setAllowsEmptySelection, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setUsesAlternatingRowBackgroundColors, arginfo_class_NSTableView_setUsesAlternatingRowBackgroundColors, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, backgroundColor, arginfo_class_NSTableView_backgroundColor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setBackgroundColor, arginfo_class_NSTableView_setBackgroundColor, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, headerView, arginfo_class_NSTableView_headerView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setHeaderView, arginfo_class_NSTableView_setHeaderView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, preparedCellAtColumnRow, arginfo_class_NSTableView_preparedCellAtColumnRow, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, viewAtColumnRowMakeIfNecessary, arginfo_class_NSTableView_viewAtColumnRowMakeIfNecessary, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, doubleAction, arginfo_class_NSTableView_doubleAction, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, setDoubleAction, arginfo_class_NSTableView_setDoubleAction, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, clickedRow, arginfo_class_NSTableView_clickedRow, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, scrollRowToVisible, arginfo_class_NSTableView_scrollRowToVisible, ZEND_ACC_PUBLIC)
	ZEND_ME(NSTableView, rowForView, arginfo_class_NSTableView_rowForView, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSOutlineView_methods[] = {
	ZEND_ME(NSOutlineView, outlineTableColumn, arginfo_class_NSOutlineView_outlineTableColumn, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, setOutlineTableColumn, arginfo_class_NSOutlineView_setOutlineTableColumn, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, expandItem, arginfo_class_NSOutlineView_expandItem, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, collapseItem, arginfo_class_NSOutlineView_collapseItem, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, isItemExpanded, arginfo_class_NSOutlineView_isItemExpanded, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, itemAtRow, arginfo_class_NSOutlineView_itemAtRow, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, rowForItem, arginfo_class_NSOutlineView_rowForItem, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, reloadItemReloadChildren, arginfo_class_NSOutlineView_reloadItemReloadChildren, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, indentationPerLevel, arginfo_class_NSOutlineView_indentationPerLevel, ZEND_ACC_PUBLIC)
	ZEND_ME(NSOutlineView, setIndentationPerLevel, arginfo_class_NSOutlineView_setIndentationPerLevel, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_NSCell_methods[] = {
	ZEND_ME(NSCell, objectValue, arginfo_class_NSCell_objectValue, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCell, sendsActionOnEndEditing, arginfo_class_NSCell_sendsActionOnEndEditing, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCell, setSendsActionOnEndEditing, arginfo_class_NSCell_setSendsActionOnEndEditing, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCell, startTrackingAtInView, arginfo_class_NSCell_startTrackingAtInView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCell, continueTrackingAtInView, arginfo_class_NSCell_continueTrackingAtInView, ZEND_ACC_PUBLIC)
	ZEND_ME(NSCell, stopTrackingAtInViewMouseIsUp, arginfo_class_NSCell_stopTrackingAtInViewMouseIsUp, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSIndexSet(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSIndexSet", class_NSIndexSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSMutableIndexSet(zend_class_entry *class_entry_NSIndexSet)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSMutableIndexSet", class_NSMutableIndexSet_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSIndexSet, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSTableColumn(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSTableColumn", class_NSTableColumn_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	zval const_RESIZING_MASK_NONE_value;
	ZVAL_LONG(&const_RESIZING_MASK_NONE_value, NSTableColumnNoResizing);
	zend_string *const_RESIZING_MASK_NONE_name = zend_string_init_interned("RESIZING_MASK_NONE", sizeof("RESIZING_MASK_NONE") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_RESIZING_MASK_NONE_name, &const_RESIZING_MASK_NONE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_RESIZING_MASK_NONE_name);

	zval const_RESIZING_MASK_AUTORESIZING_value;
	ZVAL_LONG(&const_RESIZING_MASK_AUTORESIZING_value, NSTableColumnAutoresizingMask);
	zend_string *const_RESIZING_MASK_AUTORESIZING_name = zend_string_init_interned("RESIZING_MASK_AUTORESIZING", sizeof("RESIZING_MASK_AUTORESIZING") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_RESIZING_MASK_AUTORESIZING_name, &const_RESIZING_MASK_AUTORESIZING_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_RESIZING_MASK_AUTORESIZING_name);

	zval const_RESIZING_MASK_USER_RESIZING_value;
	ZVAL_LONG(&const_RESIZING_MASK_USER_RESIZING_value, NSTableColumnUserResizingMask);
	zend_string *const_RESIZING_MASK_USER_RESIZING_name = zend_string_init_interned("RESIZING_MASK_USER_RESIZING", sizeof("RESIZING_MASK_USER_RESIZING") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_RESIZING_MASK_USER_RESIZING_name, &const_RESIZING_MASK_USER_RESIZING_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_RESIZING_MASK_USER_RESIZING_name);

	return class_entry;
}

static zend_class_entry *register_class_NSTableHeaderView(zend_class_entry *class_entry_NSView)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSTableHeaderView", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSView, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSTableCellView(zend_class_entry *class_entry_NSView)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSTableCellView", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSView, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSTableView(zend_class_entry *class_entry_NSControl)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSTableView", class_NSTableView_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSControl, ZEND_ACC_NOT_SERIALIZABLE);

	zval const_ANIMATION_EFFECT_NONE_value;
	ZVAL_LONG(&const_ANIMATION_EFFECT_NONE_value, NSTableViewAnimationEffectNone);
	zend_string *const_ANIMATION_EFFECT_NONE_name = zend_string_init_interned("ANIMATION_EFFECT_NONE", sizeof("ANIMATION_EFFECT_NONE") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_EFFECT_NONE_name, &const_ANIMATION_EFFECT_NONE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_EFFECT_NONE_name);

	zval const_ANIMATION_EFFECT_FADE_value;
	ZVAL_LONG(&const_ANIMATION_EFFECT_FADE_value, NSTableViewAnimationEffectFade);
	zend_string *const_ANIMATION_EFFECT_FADE_name = zend_string_init_interned("ANIMATION_EFFECT_FADE", sizeof("ANIMATION_EFFECT_FADE") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_EFFECT_FADE_name, &const_ANIMATION_EFFECT_FADE_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_EFFECT_FADE_name);

	zval const_ANIMATION_EFFECT_GAP_value;
	ZVAL_LONG(&const_ANIMATION_EFFECT_GAP_value, NSTableViewAnimationEffectGap);
	zend_string *const_ANIMATION_EFFECT_GAP_name = zend_string_init_interned("ANIMATION_EFFECT_GAP", sizeof("ANIMATION_EFFECT_GAP") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_EFFECT_GAP_name, &const_ANIMATION_EFFECT_GAP_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_EFFECT_GAP_name);

	zval const_ANIMATION_SLIDE_UP_value;
	ZVAL_LONG(&const_ANIMATION_SLIDE_UP_value, NSTableViewAnimationSlideUp);
	zend_string *const_ANIMATION_SLIDE_UP_name = zend_string_init_interned("ANIMATION_SLIDE_UP", sizeof("ANIMATION_SLIDE_UP") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_SLIDE_UP_name, &const_ANIMATION_SLIDE_UP_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_SLIDE_UP_name);

	zval const_ANIMATION_SLIDE_DOWN_value;
	ZVAL_LONG(&const_ANIMATION_SLIDE_DOWN_value, NSTableViewAnimationSlideDown);
	zend_string *const_ANIMATION_SLIDE_DOWN_name = zend_string_init_interned("ANIMATION_SLIDE_DOWN", sizeof("ANIMATION_SLIDE_DOWN") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_SLIDE_DOWN_name, &const_ANIMATION_SLIDE_DOWN_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_SLIDE_DOWN_name);

	zval const_ANIMATION_SLIDE_LEFT_value;
	ZVAL_LONG(&const_ANIMATION_SLIDE_LEFT_value, NSTableViewAnimationSlideLeft);
	zend_string *const_ANIMATION_SLIDE_LEFT_name = zend_string_init_interned("ANIMATION_SLIDE_LEFT", sizeof("ANIMATION_SLIDE_LEFT") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_SLIDE_LEFT_name, &const_ANIMATION_SLIDE_LEFT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_SLIDE_LEFT_name);

	zval const_ANIMATION_SLIDE_RIGHT_value;
	ZVAL_LONG(&const_ANIMATION_SLIDE_RIGHT_value, NSTableViewAnimationSlideRight);
	zend_string *const_ANIMATION_SLIDE_RIGHT_name = zend_string_init_interned("ANIMATION_SLIDE_RIGHT", sizeof("ANIMATION_SLIDE_RIGHT") - 1, 1);
	zend_declare_typed_class_constant(class_entry, const_ANIMATION_SLIDE_RIGHT_name, &const_ANIMATION_SLIDE_RIGHT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(const_ANIMATION_SLIDE_RIGHT_name);

	return class_entry;
}

static zend_class_entry *register_class_NSOutlineView(zend_class_entry *class_entry_NSTableView)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSOutlineView", class_NSOutlineView_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSTableView, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_NSCell(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSCell", class_NSCell_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
