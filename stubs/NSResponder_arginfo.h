/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 14fd773cb46153ff9098d9b8a6a86f38f5f80ee6 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_NSResponder_nextResponder, 0, 0, NSResponder, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSResponder_setNextResponder, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, nextResponder, NSResponder, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSResponder_acceptsFirstResponder, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSResponder_interpretKeyEvents, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, eventArray, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_NSResponder_mouseMoved, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, event, NSEvent, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_NSResponder_mouseEntered arginfo_class_NSResponder_mouseMoved

#define arginfo_class_NSResponder_mouseExited arginfo_class_NSResponder_mouseMoved

#define arginfo_class_NSResponder_scrollWheel arginfo_class_NSResponder_mouseMoved

ZEND_METHOD(NSResponder, nextResponder);
ZEND_METHOD(NSResponder, setNextResponder);
ZEND_METHOD(NSResponder, acceptsFirstResponder);
ZEND_METHOD(NSResponder, interpretKeyEvents);
ZEND_METHOD(NSResponder, mouseMoved);
ZEND_METHOD(NSResponder, mouseEntered);
ZEND_METHOD(NSResponder, mouseExited);
ZEND_METHOD(NSResponder, scrollWheel);

static const zend_function_entry class_NSResponder_methods[] = {
	ZEND_ME(NSResponder, nextResponder, arginfo_class_NSResponder_nextResponder, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, setNextResponder, arginfo_class_NSResponder_setNextResponder, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, acceptsFirstResponder, arginfo_class_NSResponder_acceptsFirstResponder, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, interpretKeyEvents, arginfo_class_NSResponder_interpretKeyEvents, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, mouseMoved, arginfo_class_NSResponder_mouseMoved, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, mouseEntered, arginfo_class_NSResponder_mouseEntered, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, mouseExited, arginfo_class_NSResponder_mouseExited, ZEND_ACC_PUBLIC)
	ZEND_ME(NSResponder, scrollWheel, arginfo_class_NSResponder_scrollWheel, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_NSResponder(zend_class_entry *class_entry_NSObject)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "NSResponder", class_NSResponder_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_NSObject, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
