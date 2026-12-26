/*
 * The general pasteboard and private ones. Not a UI class: any thread may call it.
 */

#include "runtime.h"
#include "controls.h"
#include "../stubs/NSPasteboard_arginfo.h"

#include <objc/runtime.h>

void appkit_register_NSPasteboard(int module_number)
{
	register_NSPasteboard_symbols(module_number);

	APPKIT_MAP(NSPasteboard, appkit_ce_NSObject);
}

ANY_METHOD(NSPasteboard, generalPasteboard, PARSE_NONE, appkit_box_objc(return_value, [NSPasteboard generalPasteboard]);)
ANY_METHOD(NSPasteboard, pasteboardWithUniqueName, PARSE_NONE, appkit_box_objc(return_value, [NSPasteboard pasteboardWithUniqueName]);)
ANY_VOID_METHOD(NSPasteboard, NSPasteboard, releaseGlobally, releaseGlobally)
ANY_LONG_GET(NSPasteboard, NSPasteboard, clearContents, clearContents)

ZEND_METHOD(NSPasteboard, writeObjects)
{
	HashTable *ht;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(ht)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSArray *objects = appkit_object_array(ht, appkit_ce_NSObject, 1);
		if (objects == nil) {
			RETURN_THROWS();
		}
		RETURN_BOOL([SELF(NSPasteboard) writeObjects:objects]);
	APPKIT_END
}

ZEND_METHOD(NSPasteboard, readObjectsForClassesOptions)
{
	HashTable *ht, *options = NULL;
	zval *entry;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY_HT(ht)
		Z_PARAM_ARRAY_HT_OR_NULL(options)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSMutableArray *classes = [NSMutableArray arrayWithCapacity:zend_hash_num_elements(ht)];
		ZEND_HASH_FOREACH_VAL(ht, entry) {
			ZVAL_DEREF(entry);
			if (Z_TYPE_P(entry) == IS_STRING) {
				/* No class of that name is Nil, which the array raises NSInvalidArgumentException for. */
				[classes addObject:objc_getClass(Z_STRVAL_P(entry))];
			}
		} ZEND_HASH_FOREACH_END();
		NSDictionary *dictionary = options != NULL ? appkit_nsdictionary(options, 2) : nil;
		if (EG(exception) != NULL) {
			RETURN_THROWS();
		}
		NSArray *objects = [SELF(NSPasteboard) readObjectsForClasses:classes options:dictionary];
		if (objects == nil) { RETURN_NULL(); }
		array_init_size(return_value, (uint32_t) [objects count]);
		for (id object in objects) {
			zval value;
			appkit_zval_from_id(&value, object);
			add_next_index_zval(return_value, &value);
		}
	APPKIT_END
}

ZEND_METHOD(NSPasteboard, setStringForType)
{
	zend_string *string, *type;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(string)
		Z_PARAM_STR(type)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		RETURN_BOOL([SELF(NSPasteboard) setString:appkit_nsstring(string) forType:appkit_nsstring(type)]);
	APPKIT_END
}

ANY_LONG_GET(NSPasteboard, NSPasteboard, changeCount, changeCount)

ZEND_METHOD(NSPasteboard, availableTypeFromArray)
{
	HashTable *ht;
	zval *entry;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(ht)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSMutableArray *types = [NSMutableArray arrayWithCapacity:zend_hash_num_elements(ht)];
		ZEND_HASH_FOREACH_VAL(ht, entry) {
			ZVAL_DEREF(entry);
			if (Z_TYPE_P(entry) == IS_STRING) {
				[types addObject:appkit_nsstring(Z_STR_P(entry))];
			}
		} ZEND_HASH_FOREACH_END();
		NSString *type = [SELF(NSPasteboard) availableTypeFromArray:types];
		if (type == nil) { RETURN_NULL(); }
		RETURN_STR(appkit_zend_string((CFStringRef) type));
	APPKIT_END
}

ANY_METHOD(NSPasteboard, stringForType, PARSE_STR,
	NSString *s = [SELF(NSPasteboard) stringForType:appkit_nsstring(v)];
	if (s == nil) { RETURN_NULL(); }
	RETURN_STR(appkit_zend_string((CFStringRef) s));
)
