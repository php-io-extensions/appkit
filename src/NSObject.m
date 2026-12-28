#include "runtime.h"
#include "controls.h"
#include "../stubs/NSObject_arginfo.h"
#include "../stubs/NSResponder_arginfo.h"

#include <objc/runtime.h>

void appkit_register_NSObject(void)
{
	appkit_ce_NSObject = register_class_NSObject();
	appkit_object_setup(appkit_ce_NSObject);
	appkit_map_objc_class("NSObject", appkit_ce_NSObject);

	appkit_ce_NSString = register_class_NSString(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSString);
	appkit_map_objc_class("NSString", appkit_ce_NSString);

	appkit_ce_NSNumber = register_class_NSNumber(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSNumber);
	appkit_map_objc_class("NSNumber", appkit_ce_NSNumber);
	APPKIT_MAP(NSURL, appkit_ce_NSObject);
	APPKIT_MAP(NSFileManager, appkit_ce_NSObject);
}

ZEND_METHOD(NSString, stringWithString)
{
	zend_string *string;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(string)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(id) appkit_called_class(execute_data) stringWithString:appkit_nsstring(string)]);
	APPKIT_END
}

ZEND_METHOD(NSString, UTF8String)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		const char *utf8 = [(NSString *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) UTF8String];

		if (utf8 == NULL) {
			RETURN_NULL();
		}
		RETURN_STRING(utf8);
	APPKIT_END
}

ZEND_METHOD(NSString, sizeWithAttributes)
{
	HashTable *attributes;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(attributes)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		NSDictionary *dictionary = appkit_nsdictionary(attributes, 1);
		if (dictionary == nil) {
			RETURN_THROWS();
		}
		appkit_return_size(return_value, [(NSString *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) sizeWithAttributes:dictionary]);
	APPKIT_END
}

ZEND_METHOD(NSNumber, numberWithInteger)
{
	zend_long value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSNumber numberWithInteger:(NSInteger) value]);
	APPKIT_END
}

ZEND_METHOD(NSNumber, integerValue)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_LONG((zend_long) [(NSNumber *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) integerValue]);
	APPKIT_END
}

ZEND_METHOD(NSNumber, numberWithDouble)
{
	double value;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(value)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [NSNumber numberWithDouble:value]);
	APPKIT_END
}

ZEND_METHOD(NSNumber, doubleValue)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_DOUBLE([(NSNumber *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) doubleValue]);
	APPKIT_END
}

/* NSURL */
ANY_METHOD(NSURL, fileURLWithPath, PARSE_STR, appkit_box_objc(return_value, [NSURL fileURLWithPath:appkit_nsstring(v)]);)
ANY_STR_GET_OR_NULL(NSURL, NSURL, path, path)
ANY_METHOD(NSURL, URLWithString, PARSE_STR, appkit_box_objc(return_value, [NSURL URLWithString:appkit_nsstring(v)]);)
ANY_STR_GET_OR_NULL(NSURL, NSURL, absoluteString, absoluteString)

/* NSFileManager */
ANY_METHOD(NSFileManager, defaultManager, PARSE_NONE, appkit_box_objc(return_value, [NSFileManager defaultManager]);)

ZEND_METHOD(NSFileManager, trashItemAtURLResultingItemURLError)
{
	zend_object *url;
	zval *resulting_ref, *error_ref;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(url, appkit_ce_NSURL)
		Z_PARAM_ZVAL(resulting_ref)
		Z_PARAM_ZVAL(error_ref)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
	NSURL *resulting = nil;
	NSError *error = nil;
	BOOL trashed = [SELF(NSFileManager) trashItemAtURL:(NSURL *) APPKIT_ID(url) resultingItemURL:&resulting error:&error];
	zval boxed_resulting, boxed_error;

	appkit_box_objc(&boxed_resulting, resulting);
	ZEND_TRY_ASSIGN_REF_TMP(resulting_ref, &boxed_resulting);
	appkit_box_objc(&boxed_error, error);
	ZEND_TRY_ASSIGN_REF_TMP(error_ref, &boxed_error);
	RETURN_BOOL(trashed);
	APPKIT_END
}

void appkit_register_NSResponder(void)
{
	appkit_ce_NSResponder = register_class_NSResponder(appkit_ce_NSObject);
	appkit_object_setup(appkit_ce_NSResponder);
	appkit_map_objc_class("NSResponder", appkit_ce_NSResponder);
}

ZEND_METHOD(NSResponder, nextResponder)
{
	ZEND_PARSE_PARAMETERS_NONE();
	APPKIT_REQUIRE_MAIN_THREAD();

	APPKIT_BEGIN
		appkit_box_objc(return_value, [(NSResponder *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) nextResponder]);
	APPKIT_END
}

ZEND_METHOD(NSResponder, setNextResponder)
{
	zend_object *next = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(next, appkit_ce_NSResponder)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD();

	APPKIT_BEGIN
		[(NSResponder *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) setNextResponder:(NSResponder *) (next != NULL ? APPKIT_ID(next) : nil)];
	APPKIT_END
}

ZEND_METHOD(NSResponder, acceptsFirstResponder)
{
	ZEND_PARSE_PARAMETERS_NONE();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-nsresponder-accepts-first-responder */

	APPKIT_BEGIN
		RETURN_BOOL([(NSResponder *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) acceptsFirstResponder]);
	APPKIT_END
}

ZEND_METHOD(NSResponder, interpretKeyEvents)
{
	HashTable *events;
	zval *entry;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(events)
	ZEND_PARSE_PARAMETERS_END();
	APPKIT_REQUIRE_MAIN_THREAD(); /* binding:main-thread-nsresponder-interpret-key-events */

	APPKIT_BEGIN
		/* The list's NSEvents, as given; an entry that is no AppKit object is left out. */
		NSMutableArray *list = [NSMutableArray arrayWithCapacity:zend_hash_num_elements(events)];
		ZEND_HASH_FOREACH_VAL(events, entry) {
			ZVAL_DEREF(entry);
			if (Z_TYPE_P(entry) == IS_OBJECT && instanceof_function(Z_OBJCE_P(entry), appkit_ce_NSObject)) {
				[list addObject:APPKIT_ID(Z_OBJ_P(entry))];
			}
		} ZEND_HASH_FOREACH_END();
		[(NSResponder *) APPKIT_ID(Z_OBJ_P(ZEND_THIS)) interpretKeyEvents:list];
	APPKIT_END
}

OBJ_SET(NSResponder, NSResponder, mouseMoved, mouseMoved, appkit_ce_NSEvent, NSEvent *) /* binding:main-thread-nsresponder-mouse-moved */
OBJ_SET(NSResponder, NSResponder, mouseEntered, mouseEntered, appkit_ce_NSEvent, NSEvent *) /* binding:main-thread-nsresponder-mouse-entered */
OBJ_SET(NSResponder, NSResponder, mouseExited, mouseExited, appkit_ce_NSEvent, NSEvent *) /* binding:main-thread-nsresponder-mouse-exited */
OBJ_SET(NSResponder, NSResponder, scrollWheel, scrollWheel, appkit_ce_NSEvent, NSEvent *) /* binding:main-thread-nsresponder-scroll-wheel */

ZEND_METHOD(NSObject, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(NSObject, className)
{
	ZEND_PARSE_PARAMETERS_NONE();

	/* -class, not object_getClass(): key-value observing swaps in a subclass the program never sees. */
	RETURN_STRING(class_getName([APPKIT_ID(Z_OBJ_P(ZEND_THIS)) class]));
}

ZEND_METHOD(NSObject, isKindOfClass)
{
	zend_string *class_name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(class_name)
	ZEND_PARSE_PARAMETERS_END();

	Class cls = objc_getClass(ZSTR_VAL(class_name));

	if (cls == Nil) {
		RETURN_FALSE;
	}

	APPKIT_BEGIN
		RETURN_BOOL([APPKIT_ID(Z_OBJ_P(ZEND_THIS)) isKindOfClass:cls]);
	APPKIT_END
}

ZEND_METHOD(NSObject, respondsToSelector)
{
	zend_string *selector;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(selector)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		RETURN_BOOL([APPKIT_ID(Z_OBJ_P(ZEND_THIS)) respondsToSelector:sel_registerName(ZSTR_VAL(selector))]);
	APPKIT_END
}

ZEND_METHOD(NSObject, isEqual)
{
	zend_object *other = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(other, appkit_ce_NSObject)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		RETURN_BOOL([APPKIT_ID(Z_OBJ_P(ZEND_THIS)) isEqual:(other != NULL ? APPKIT_ID(other) : nil)]);
	APPKIT_END
}

ZEND_METHOD(NSObject, hash)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_LONG((zend_long) [APPKIT_ID(Z_OBJ_P(ZEND_THIS)) hash]);
	APPKIT_END
}

ZEND_METHOD(NSObject, description)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETURN_STR(appkit_zend_string((CFStringRef) [APPKIT_ID(Z_OBJ_P(ZEND_THIS)) description]));
	APPKIT_END
}

ZEND_METHOD(NSObject, pointer)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) (uintptr_t) APPKIT_ID(Z_OBJ_P(ZEND_THIS)));
}

/*
 * "an NSView", "a CALayer": the article a class name takes, read as it is said
 * aloud. A leading capital whose letter name starts with a vowel sound (A, E, F,
 * H, I, L, M, N, O, R, S, X) or a lowercase vowel takes "an".
 */
static const char *appkit_article(const char *name)
{
	return name[0] != '\0' && strchr("AEFHILMNORSXaeiou", name[0]) != NULL ? "an" : "a";
}

ZEND_METHOD(NSObject, fromPointer)
{
	zend_long pointer;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(pointer)
	ZEND_PARSE_PARAMETERS_END();
	if (pointer == 0) {
		zend_argument_value_error(1, "must not be a null address");
		RETURN_THROWS();
	}

	APPKIT_BEGIN
		id object = (id) (uintptr_t) pointer;
		zend_class_entry *called = zend_get_called_scope(execute_data);
		appkit_box_objc(return_value, object);
		if (!instanceof_function(Z_OBJCE_P(return_value), called)) {
			/* -class, as className() reads it: key-value observing swaps in a subclass the program never sees. */
			const char *actual = class_getName([object class]);
			zval_ptr_dtor(return_value);
			ZVAL_NULL(return_value);
			zend_type_error("The object at %p is %s %s, not %s %s",
				(void *) (uintptr_t) pointer,
				appkit_article(actual), actual,
				appkit_article(ZSTR_VAL(called->name)), ZSTR_VAL(called->name));
			RETURN_THROWS();
		}
	APPKIT_END
}
