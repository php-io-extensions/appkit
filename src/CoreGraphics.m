#include "runtime.h"
#import <CoreText/CoreText.h>
#import <Accelerate/Accelerate.h>
#include "../stubs/CoreGraphics_arginfo.h"

_Static_assert(kCGInterpolationDefault == 0 && kCGInterpolationNone == 1 && kCGInterpolationLow == 2 && kCGInterpolationHigh == 3
	&& kCGInterpolationMedium == 4, "CGInterpolationQuality values moved");
_Static_assert(kCGBlendModeNormal == 0 && kCGBlendModeLuminosity == 15 && kCGBlendModeClear == 16 && kCGBlendModeCopy == 17
	&& kCGBlendModeXOR == 25 && kCGBlendModePlusLighter == 27, "CGBlendMode values moved");
_Static_assert(kCGLineCapButt == 0 && kCGLineCapRound == 1 && kCGLineCapSquare == 2, "CGLineCap values moved");
_Static_assert(kCGLineJoinMiter == 0 && kCGLineJoinRound == 1 && kCGLineJoinBevel == 2, "CGLineJoin values moved");
_Static_assert(kCGTextFill == 0 && kCGTextStroke == 1 && kCGTextFillStroke == 2 && kCGTextInvisible == 3 && kCGTextFillClip == 4
	&& kCGTextStrokeClip == 5 && kCGTextFillStrokeClip == 6 && kCGTextClip == 7, "CGTextDrawingMode values moved");

void appkit_register_CoreGraphics(int module_number)
{
	register_CoreGraphics_symbols(module_number);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);

	appkit_ce_CGInterpolationQuality = register_class_CGInterpolationQuality();
	appkit_ce_CGLineCap = register_class_CGLineCap();
	appkit_ce_CGLineJoin = register_class_CGLineJoin();
	appkit_ce_CGAffineTransform = register_class_CGAffineTransform();
	appkit_ce_CGPath = register_class_CGPath(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGPath);
	appkit_ce_CGGradient = register_class_CGGradient(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGGradient);
	appkit_ce_CGFont = register_class_CGFont(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGFont);
	appkit_ce_CTFont = register_class_CTFont(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CTFont);
	appkit_ce_CTFontDescriptor = register_class_CTFontDescriptor(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CTFontDescriptor);
	appkit_ce_CTLine = register_class_CTLine(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CTLine);
	appkit_ce_CTFramesetter = register_class_CTFramesetter(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CTFramesetter);
	appkit_ce_CTFrame = register_class_CTFrame(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CTFrame);
	appkit_ce_CGTextDrawingMode = register_class_CGTextDrawingMode();
	appkit_ce_CGContext = register_class_CGContext(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGContext);

	appkit_ce_CFData = register_class_CFData(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CFData);
	appkit_ce_CFRange = register_class_CFRange();
	appkit_ce_CGDataProvider = register_class_CGDataProvider(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGDataProvider);
	appkit_ce_CGColorSpace = register_class_CGColorSpace(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGColorSpace);
	appkit_ce_CGColor = register_class_CGColor(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGColor);
	appkit_ce_CGImage = register_class_CGImage(appkit_ce_CFType);
	appkit_object_setup(appkit_ce_CGImage);
	appkit_ce_CGBlendMode = register_class_CGBlendMode();
	appkit_ce_CGBitmapContext = register_class_CGBitmapContext(appkit_ce_CGContext);
	appkit_object_setup(appkit_ce_CGBitmapContext);
}

/* Box a +1 reference a Create function answered, then drop that reference: the wrapper holds its own. */
static void appkit_return_created(zval *return_value, CFTypeRef created)
{
	appkit_box_cf(return_value, created);
	if (created != NULL) {
		CFRelease(created);
	}
}

ZEND_METHOD(CFData, create)
{
	zend_object *allocator;
	zend_string *bytes = NULL;
	zend_long address = 0;
	zend_long length;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(allocator, appkit_ce_CFAllocator)
		Z_PARAM_STR_OR_LONG(bytes, address)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	CFAllocatorRef cf_allocator = allocator != NULL ? (CFAllocatorRef) APPKIT_CF(allocator) : NULL;

	if (bytes != NULL) {
		if (!APPKIT_PROBE_OFF("cfdata-string-length") && (length > (zend_long) ZSTR_LEN(bytes))) {
			zend_argument_value_error(3, "must not exceed the %zu bytes of $bytes", ZSTR_LEN(bytes)); /* binding:cfdata-string-length */
			RETURN_THROWS();
		}
		appkit_return_created(return_value, CFDataCreate(cf_allocator, (const UInt8 *) ZSTR_VAL(bytes), (CFIndex) length));
		return;
	}
	if (!APPKIT_PROBE_OFF("cfdata-null-address") && (address == 0 && length > 0)) {
		zend_argument_value_error(2, "must not be a null address when $length is above 0"); /* binding:cfdata-null-address */
		RETURN_THROWS();
	}

	/* The address is trusted: another extension's buffer address with its byte count. */
	appkit_return_created(return_value, CFDataCreate(cf_allocator, (const UInt8 *) (uintptr_t) address, (CFIndex) length));
}

ZEND_METHOD(CFData, createMutable)
{
	zend_object *allocator;
	zend_long capacity;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(allocator, appkit_ce_CFAllocator)
		Z_PARAM_LONG(capacity)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
	appkit_return_created(return_value, CFDataCreateMutable(allocator != NULL ? (CFAllocatorRef) APPKIT_CF(allocator) : NULL, (CFIndex) capacity));
	APPKIT_END
}

ZEND_METHOD(CFData, getLength)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CFDataGetLength((CFDataRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
}

ZEND_METHOD(CFData, getMutableBytePtr)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
	RETVAL_LONG((zend_long) (uintptr_t) CFDataGetMutableBytePtr((CFMutableDataRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
	APPKIT_END
}

ZEND_METHOD(CFData, getBytes)
{
	zend_object *range_obj;
	zval *buffer;
	NSRange range;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(range_obj, appkit_ce_CFRange)
		Z_PARAM_ZVAL(buffer)
	ZEND_PARSE_PARAMETERS_END();

	/* A CFRange holds its two integers as an NSRange does: location, then length. */
	if (!appkit_range_from(range_obj, 1, &range)) {
		RETURN_THROWS();
	}

	/* The buffer Core Foundation fills is a PHP string of the range's length. */
	zend_string *bytes = zend_string_alloc(range.length, 0);
	@autoreleasepool {
		@try {
			CFDataGetBytes((CFDataRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), CFRangeMake((CFIndex) range.location, (CFIndex) range.length), (UInt8 *) ZSTR_VAL(bytes));
		} @catch (NSException *appkit_exception) {
			/* APPKIT_END's translation, with the buffer given back first. */
			zend_string_release(bytes);
			appkit_throw_nsexception(appkit_exception);
			RETURN_THROWS();
		}
	}
	ZSTR_VAL(bytes)[range.length] = '\0';
	ZEND_TRY_ASSIGN_REF_STR(buffer, bytes);
}

ZEND_METHOD(CFData, setLength)
{
	zend_long length;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
	CFDataSetLength((CFMutableDataRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), (CFIndex) length);
	APPKIT_END
}

ZEND_METHOD(CFRange, __construct)
{
	zend_long location, length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(location)
		Z_PARAM_LONG(length)
	ZEND_PARSE_PARAMETERS_END();

	ZVAL_LONG(OBJ_PROP_NUM(Z_OBJ_P(ZEND_THIS), 0), location);
	ZVAL_LONG(OBJ_PROP_NUM(Z_OBJ_P(ZEND_THIS), 1), length);
}

ZEND_METHOD(CGDataProvider, createWithCFData)
{
	zend_object *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(data, appkit_ce_CFData)
	ZEND_PARSE_PARAMETERS_END();

	appkit_return_created(return_value, CGDataProviderCreateWithCFData((CFDataRef) APPKIT_CF(data)));
}

ZEND_METHOD(CGDataProvider, createWithURL)
{
	zend_object *url_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(url_obj, appkit_ce_NSURL)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_return_created(return_value, CGDataProviderCreateWithURL((CFURLRef) APPKIT_ID(url_obj)));
	APPKIT_END
}

/* The provider's info is the address itself: getBytePointer hands it back, and nothing is owned or freed. */
static const void *appkit_direct_provider_bytes(void *info)
{
	return info;
}

static void appkit_direct_provider_release_bytes(void *info, const void *bytes)
{
}

ZEND_METHOD(CGDataProvider, createDirect)
{
	zend_long address, size;
	static const CGDataProviderDirectCallbacks callbacks = {
		0, appkit_direct_provider_bytes, appkit_direct_provider_release_bytes, NULL, NULL,
	};

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(address)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	appkit_return_created(return_value, CGDataProviderCreateDirect((void *) (uintptr_t) address, (off_t) size, &callbacks));
}

ZEND_METHOD(CGColorSpace, createWithName)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_return_created(return_value, CGColorSpaceCreateWithName((CFStringRef) appkit_nsstring(name)));
	APPKIT_END
}

ZEND_METHOD(CGColorSpace, copyICCData)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_return_created(return_value, CGColorSpaceCopyICCData((CGColorSpaceRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
	APPKIT_END
}

ZEND_METHOD(CGImage, create)
{
	zend_long width, height, bits_per_component, bits_per_pixel, bytes_per_row, bitmap_info, intent;
	zend_object *space, *provider;
	HashTable *decode_list;
	bool should_interpolate;

	ZEND_PARSE_PARAMETERS_START(11, 11)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(bits_per_component)
		Z_PARAM_LONG(bits_per_pixel)
		Z_PARAM_LONG(bytes_per_row)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(space, appkit_ce_CGColorSpace)
		Z_PARAM_LONG(bitmap_info)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(provider, appkit_ce_CGDataProvider)
		Z_PARAM_ARRAY_HT_OR_NULL(decode_list)
		Z_PARAM_BOOL(should_interpolate)
		Z_PARAM_LONG(intent)
	ZEND_PARSE_PARAMETERS_END();

	CGColorSpaceRef cg_space = space != NULL ? (CGColorSpaceRef) APPKIT_CF(space) : NULL;
	CGFloat *decode = NULL;

	if (decode_list != NULL) {
		/* Core Graphics reads two values per colour component of the space; an image mask (no space) has one component. */
		size_t needed = 2 * (cg_space != NULL ? CGColorSpaceGetNumberOfComponents(cg_space) : 1);
		uint32_t given = zend_hash_num_elements(decode_list);
		if (!APPKIT_PROBE_OFF("cgimage-decode-length") && (given < needed)) {
			zend_argument_value_error(9, "must hold %zu values for that colour space, %u given", needed, given); /* binding:cgimage-decode-length */
			RETURN_THROWS();
		}
		decode = ecalloc(given > 0 ? given : 1, sizeof(CGFloat));
		uint32_t at = 0;
		zval *entry;
		ZEND_HASH_FOREACH_VAL(decode_list, entry) {
			decode[at++] = (CGFloat) zval_get_double(entry);
		} ZEND_HASH_FOREACH_END();
	}

	CGImageRef image = CGImageCreate((size_t) width, (size_t) height, (size_t) bits_per_component, (size_t) bits_per_pixel, (size_t) bytes_per_row,
		cg_space, (CGBitmapInfo) bitmap_info, provider != NULL ? (CGDataProviderRef) APPKIT_CF(provider) : NULL, decode, should_interpolate,
		(CGColorRenderingIntent) intent);
	if (decode != NULL) {
		efree(decode);
	}
	appkit_return_created(return_value, image);
}

ZEND_METHOD(CGImage, getWidth)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CGImageGetWidth((CGImageRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
}

ZEND_METHOD(CGImage, getHeight)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) CGImageGetHeight((CGImageRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
}

ZEND_METHOD(CGImage, createWithImageInRect)
{
	zend_object *image, *rect_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(image, appkit_ce_CGImage)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 2, &rect)) {
		RETURN_THROWS();
	}

	appkit_return_created(return_value, CGImageCreateWithImageInRect((CGImageRef) APPKIT_CF(image), NSRectToCGRect(rect)));
}

#define THIS_CONTEXT ((CGContextRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)))

ZEND_METHOD(CGContext, setBlendMode)
{
	zend_object *mode;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(mode, appkit_ce_CGBlendMode)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetBlendMode(THIS_CONTEXT, (CGBlendMode) appkit_enum_value(mode, 0));
}

ZEND_METHOD(CGBitmapContext, create)
{
	zend_long data, width, height, bits_per_component, bytes_per_row, bitmap_info;
	zend_object *space;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(bits_per_component)
		Z_PARAM_LONG(bytes_per_row)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(space, appkit_ce_CGColorSpace)
		Z_PARAM_LONG(bitmap_info)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CGContextRef made = CGBitmapContextCreate((void *) (uintptr_t) data, (size_t) width, (size_t) height, (size_t) bits_per_component,
			(size_t) bytes_per_row, space != NULL ? (CGColorSpaceRef) APPKIT_CF(space) : NULL, (uint32_t) bitmap_info);
		appkit_box_cf_as(return_value, made, appkit_ce_CGBitmapContext);
		if (made != NULL) {
			CFRelease(made);
		}
	APPKIT_END
}

ZEND_METHOD(CGContext, saveGState)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextSaveGState(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, restoreGState)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextRestoreGState(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, clipToRect)
{
	zend_object *rect_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextClipToRect(THIS_CONTEXT, NSRectToCGRect(rect));
}

ZEND_METHOD(CGContext, setRGBFillColor)
{
	double red, green, blue, alpha;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetRGBFillColor(THIS_CONTEXT, (CGFloat) red, (CGFloat) green, (CGFloat) blue, (CGFloat) alpha);
}

ZEND_METHOD(CGContext, fillRect)
{
	zend_object *rect_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextFillRect(THIS_CONTEXT, NSRectToCGRect(rect));
}

ZEND_METHOD(CGBitmapContext, getData)
{
	ZEND_PARSE_PARAMETERS_NONE();
	RETURN_LONG((zend_long) (uintptr_t) CGBitmapContextGetData(THIS_CONTEXT));
}

ZEND_METHOD(CGContext, translateCTM)
{
	double tx, ty;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	CGContextTranslateCTM(THIS_CONTEXT, tx, ty);
}

ZEND_METHOD(CGContext, scaleCTM)
{
	double sx, sy;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_DOUBLE(sx)
		Z_PARAM_DOUBLE(sy)
	ZEND_PARSE_PARAMETERS_END();

	CGContextScaleCTM(THIS_CONTEXT, sx, sy);
}

ZEND_METHOD(CGContext, setInterpolationQuality)
{
	zend_object *quality;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(quality, appkit_ce_CGInterpolationQuality)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetInterpolationQuality(THIS_CONTEXT, (CGInterpolationQuality) appkit_enum_value(quality, 0));
}

ZEND_METHOD(CGContext, getInterpolationQuality)
{
	ZEND_PARSE_PARAMETERS_NONE();
	appkit_return_enum(return_value, appkit_ce_CGInterpolationQuality, (zend_long) CGContextGetInterpolationQuality(THIS_CONTEXT), false);
}

ZEND_METHOD(CGContext, drawImage)
{
	zend_object *rect_obj, *image;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
		Z_PARAM_OBJ_OF_CLASS(image, appkit_ce_CGImage)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextDrawImage(THIS_CONTEXT, NSRectToCGRect(rect), (CGImageRef) APPKIT_CF(image));
}

static bool appkit_affine_from(zend_object *obj, uint32_t arg_num, CGAffineTransform *out)
{
	static const char *names[6] = {"a", "b", "c", "d", "tx", "ty"};
	static const size_t lens[6] = {1, 1, 1, 1, 2, 2};
	double v[6];
	for (int i = 0; i < 6; i++) {
		zval rv;
		zval *prop = zend_read_property(appkit_ce_CGAffineTransform, obj, names[i], lens[i], true, &rv);
		if (Z_TYPE_P(prop) == IS_UNDEF) {
			zend_argument_value_error(arg_num, "must have initialized CGAffineTransform properties");
			return false;
		}
		v[i] = zval_get_double(prop);
	}
	*out = CGAffineTransformMake((CGFloat) v[0], (CGFloat) v[1], (CGFloat) v[2], (CGFloat) v[3], (CGFloat) v[4], (CGFloat) v[5]);
	return true;
}

ZEND_METHOD(CGAffineTransform, __construct)
{
	double a, b, c, d, tx, ty;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_DOUBLE(a)
		Z_PARAM_DOUBLE(b)
		Z_PARAM_DOUBLE(c)
		Z_PARAM_DOUBLE(d)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	zend_object *obj = Z_OBJ_P(ZEND_THIS);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "a", 1, a);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "b", 1, b);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "c", 1, c);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "d", 1, d);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "tx", 2, tx);
	zend_update_property_double(appkit_ce_CGAffineTransform, obj, "ty", 2, ty);
}

/* Box a +1 reference with a specific CFType subclass, then drop that reference. */
static void appkit_return_created_as(zval *return_value, CFTypeRef created, zend_class_entry *ce)
{
	if (created == NULL) {
		RETURN_NULL();
	}
	appkit_box_cf_as(return_value, created, ce);
	CFRelease(created);
}

ZEND_METHOD(CGPath, createMutable)
{
	ZEND_PARSE_PARAMETERS_NONE();
	appkit_return_created_as(return_value, CGPathCreateMutable(), appkit_ce_CGPath);
}

ZEND_METHOD(CGPath, moveToPoint)
{
	zend_object *m_obj;
	double x, y;
	CGAffineTransform m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(m_obj, appkit_ce_CGAffineTransform)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	const CGAffineTransform *mp = NULL;
	if (m_obj != NULL) {
		if (!appkit_affine_from(m_obj, 1, &m)) {
			RETURN_THROWS();
		}
		mp = &m;
	}
	CGPathMoveToPoint((CGMutablePathRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), mp, (CGFloat) x, (CGFloat) y);
}

ZEND_METHOD(CGPath, addLineToPoint)
{
	zend_object *m_obj;
	double x, y;
	CGAffineTransform m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(m_obj, appkit_ce_CGAffineTransform)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	const CGAffineTransform *mp = NULL;
	if (m_obj != NULL) {
		if (!appkit_affine_from(m_obj, 1, &m)) {
			RETURN_THROWS();
		}
		mp = &m;
	}
	CGPathAddLineToPoint((CGMutablePathRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), mp, (CGFloat) x, (CGFloat) y);
}

ZEND_METHOD(CGPath, addCurveToPoint)
{
	zend_object *m_obj;
	double cp1x, cp1y, cp2x, cp2y, x, y;
	CGAffineTransform m;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(m_obj, appkit_ce_CGAffineTransform)
		Z_PARAM_DOUBLE(cp1x)
		Z_PARAM_DOUBLE(cp1y)
		Z_PARAM_DOUBLE(cp2x)
		Z_PARAM_DOUBLE(cp2y)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	const CGAffineTransform *mp = NULL;
	if (m_obj != NULL) {
		if (!appkit_affine_from(m_obj, 1, &m)) {
			RETURN_THROWS();
		}
		mp = &m;
	}
	CGPathAddCurveToPoint((CGMutablePathRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), mp, (CGFloat) cp1x, (CGFloat) cp1y, (CGFloat) cp2x, (CGFloat) cp2y, (CGFloat) x, (CGFloat) y);
}

ZEND_METHOD(CGPath, closeSubpath)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGPathCloseSubpath((CGMutablePathRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)));
}

ZEND_METHOD(CGGradient, createWithColorComponents)
{
	zend_object *space_obj;
	HashTable *comp_ht;
	HashTable *loc_ht;
	zend_long count;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(space_obj, appkit_ce_CGColorSpace)
		Z_PARAM_ARRAY_HT(comp_ht)
		Z_PARAM_ARRAY_HT_OR_NULL(loc_ht)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (count < 0) {
		RETURN_NULL();
	}

	uint32_t ncomp = zend_hash_num_elements(comp_ht);
	CGFloat *comps = ncomp > 0 ? safe_emalloc(ncomp, sizeof(CGFloat), 0) : NULL;
	uint32_t i = 0;
	zval *val;
	ZEND_HASH_FOREACH_VAL(comp_ht, val) {
		comps[i++] = (CGFloat) zval_get_double(val);
	} ZEND_HASH_FOREACH_END();

	CGFloat *locs = NULL;
	if (loc_ht != NULL && count > 0) {
		locs = safe_emalloc((size_t) count, sizeof(CGFloat), 0);
		i = 0;
		ZEND_HASH_FOREACH_VAL(loc_ht, val) {
			if (i < (uint32_t) count) {
				locs[i++] = (CGFloat) zval_get_double(val);
			}
		} ZEND_HASH_FOREACH_END();
		while (i < (uint32_t) count) {
			locs[i++] = 0.0;
		}
	}

	CGColorSpaceRef space = space_obj != NULL ? (CGColorSpaceRef) APPKIT_CF(space_obj) : NULL;
	CGGradientRef grad = CGGradientCreateWithColorComponents(space, comps, locs, (size_t) count);
	if (comps != NULL) {
		efree(comps);
	}
	if (locs != NULL) {
		efree(locs);
	}
	appkit_return_created_as(return_value, grad, appkit_ce_CGGradient);
}

ZEND_METHOD(CGFont, createWithDataProvider)
{
	zend_object *provider_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(provider_obj, appkit_ce_CGDataProvider)
	ZEND_PARSE_PARAMETERS_END();

	appkit_return_created_as(return_value, CGFontCreateWithDataProvider((CGDataProviderRef) APPKIT_CF(provider_obj)), appkit_ce_CGFont);
}

ZEND_METHOD(CTFont, createWithGraphicsFont)
{
	zend_object *font_obj, *m_obj, *attr_obj;
	double size;
	CGAffineTransform m;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJ_OF_CLASS(font_obj, appkit_ce_CGFont)
		Z_PARAM_DOUBLE(size)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(m_obj, appkit_ce_CGAffineTransform)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(attr_obj, appkit_ce_CFType)
	ZEND_PARSE_PARAMETERS_END();

	const CGAffineTransform *mp = NULL;
	if (m_obj != NULL) {
		if (!appkit_affine_from(m_obj, 3, &m)) {
			RETURN_THROWS();
		}
		mp = &m;
	}
	CTFontDescriptorRef desc = attr_obj != NULL ? (CTFontDescriptorRef) APPKIT_CF(attr_obj) : NULL;
	appkit_return_created_as(return_value, CTFontCreateWithGraphicsFont((CGFontRef) APPKIT_CF(font_obj), (CGFloat) size, mp, desc), appkit_ce_CTFont);
}

ZEND_METHOD(CTFont, drawGlyphs)
{
	zend_long glyphs, positions, count;
	zend_object *ctx_obj;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(glyphs)
		Z_PARAM_LONG(positions)
		Z_PARAM_LONG(count)
		Z_PARAM_OBJ_OF_CLASS(ctx_obj, appkit_ce_CGContext)
	ZEND_PARSE_PARAMETERS_END();

	if (count > 0) {
		CTFontDrawGlyphs((CTFontRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), (const CGGlyph *) (uintptr_t) glyphs, (const CGPoint *) (uintptr_t) positions, (size_t) count, (CGContextRef) APPKIT_CF(ctx_obj));
	}
}

ZEND_METHOD(CTFont, createWithFontDescriptor)
{
	zend_object *desc_obj, *m_obj;
	double size;
	CGAffineTransform m;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(desc_obj, appkit_ce_CTFontDescriptor)
		Z_PARAM_DOUBLE(size)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(m_obj, appkit_ce_CGAffineTransform)
	ZEND_PARSE_PARAMETERS_END();

	const CGAffineTransform *mp = NULL;
	if (m_obj != NULL) {
		if (!appkit_affine_from(m_obj, 3, &m)) {
			RETURN_THROWS();
		}
		mp = &m;
	}
	APPKIT_BEGIN
		appkit_return_created_as(return_value, CTFontCreateWithFontDescriptor((CTFontDescriptorRef) APPKIT_CF(desc_obj), (CGFloat) size, mp), appkit_ce_CTFont);
	APPKIT_END
}

ZEND_METHOD(CTFont, copyFontDescriptor)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		appkit_return_created_as(return_value, CTFontCopyFontDescriptor((CTFontRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))), appkit_ce_CTFontDescriptor);
	APPKIT_END
}

ZEND_FUNCTION(CTFontManagerCreateFontDescriptorsFromURL)
{
	zend_object *url_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(url_obj, appkit_ce_NSURL)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CFArrayRef descriptors = CTFontManagerCreateFontDescriptorsFromURL((CFURLRef) APPKIT_ID(url_obj));
		if (descriptors == NULL) {
			RETURN_NULL();
		}

		CFIndex count = CFArrayGetCount(descriptors);
		array_init_size(return_value, (uint32_t) count);
		for (CFIndex at = 0; at < count; at++) {
			zval descriptor;
			appkit_box_cf_as(&descriptor, CFArrayGetValueAtIndex(descriptors, at), appkit_ce_CTFontDescriptor);
			add_next_index_zval(return_value, &descriptor);
		}
		CFRelease(descriptors);
	APPKIT_END
}

ZEND_METHOD(CTLine, createWithAttributedString)
{
	zend_object *string_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(string_obj, appkit_ce_NSAttributedString)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_return_created_as(return_value, CTLineCreateWithAttributedString((CFAttributedStringRef) APPKIT_ID(string_obj)), appkit_ce_CTLine);
	APPKIT_END
}

ZEND_METHOD(CTLine, getTypographicBounds)
{
	zval *ascent_ref, *descent_ref, *leading_ref;
	CGFloat ascent = 0, descent = 0, leading = 0;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(ascent_ref)
		Z_PARAM_ZVAL(descent_ref)
		Z_PARAM_ZVAL(leading_ref)
	ZEND_PARSE_PARAMETERS_END();

	double width = 0;
	APPKIT_BEGIN
		width = CTLineGetTypographicBounds((CTLineRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), &ascent, &descent, &leading);
	APPKIT_END
	ZEND_TRY_ASSIGN_REF_DOUBLE(ascent_ref, (double) ascent);
	ZEND_TRY_ASSIGN_REF_DOUBLE(descent_ref, (double) descent);
	ZEND_TRY_ASSIGN_REF_DOUBLE(leading_ref, (double) leading);
	RETURN_DOUBLE(width);
}

ZEND_METHOD(CTLine, getGlyphCount)
{
	ZEND_PARSE_PARAMETERS_NONE();

	APPKIT_BEGIN
		RETVAL_LONG((zend_long) CTLineGetGlyphCount((CTLineRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS))));
	APPKIT_END
}

ZEND_METHOD(CTLine, draw)
{
	zend_object *ctx_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(ctx_obj, appkit_ce_CGContext)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CTLineDraw((CTLineRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), (CGContextRef) APPKIT_CF(ctx_obj));
	APPKIT_END
}

ZEND_METHOD(CTFramesetter, createWithAttributedString)
{
	zend_object *string_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(string_obj, appkit_ce_NSAttributedString)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		appkit_return_created_as(return_value, CTFramesetterCreateWithAttributedString((CFAttributedStringRef) APPKIT_ID(string_obj)), appkit_ce_CTFramesetter);
	APPKIT_END
}

ZEND_METHOD(CTFramesetter, createFrame)
{
	zend_object *range_obj, *path_obj;
	HashTable *attributes = NULL;
	NSRange range;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJ_OF_CLASS(range_obj, appkit_ce_CFRange)
		Z_PARAM_OBJ_OF_CLASS(path_obj, appkit_ce_CGPath)
		Z_PARAM_ARRAY_HT_OR_NULL(attributes)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_range_from(range_obj, 1, &range)) {
		RETURN_THROWS();
	}

	APPKIT_BEGIN
		NSDictionary *dictionary = attributes != NULL ? appkit_nsdictionary(attributes, 3) : nil;
		if (attributes != NULL && dictionary == nil) {
			RETURN_THROWS();
		}
		appkit_return_created_as(return_value, CTFramesetterCreateFrame((CTFramesetterRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)),
			CFRangeMake((CFIndex) range.location, (CFIndex) range.length), (CGPathRef) APPKIT_CF(path_obj), (CFDictionaryRef) dictionary), appkit_ce_CTFrame);
	APPKIT_END
}

ZEND_METHOD(CTFramesetter, suggestFrameSizeWithConstraints)
{
	zend_object *range_obj, *constraints_obj;
	HashTable *attributes = NULL;
	zval *fit_ref;
	NSRange range;
	NSSize constraints;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJ_OF_CLASS(range_obj, appkit_ce_CFRange)
		Z_PARAM_ARRAY_HT_OR_NULL(attributes)
		Z_PARAM_OBJ_OF_CLASS(constraints_obj, appkit_ce_NSSize)
		Z_PARAM_ZVAL(fit_ref)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_range_from(range_obj, 1, &range) || !appkit_size_from(constraints_obj, 3, &constraints)) {
		RETURN_THROWS();
	}

	CFRange fit = CFRangeMake(0, 0);
	CGSize size = CGSizeZero;
	APPKIT_BEGIN
		NSDictionary *dictionary = attributes != NULL ? appkit_nsdictionary(attributes, 2) : nil;
		if (attributes != NULL && dictionary == nil) {
			RETURN_THROWS();
		}
		size = CTFramesetterSuggestFrameSizeWithConstraints((CTFramesetterRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)),
			CFRangeMake((CFIndex) range.location, (CFIndex) range.length), (CFDictionaryRef) dictionary,
			CGSizeMake(constraints.width, constraints.height), &fit);
	APPKIT_END

	zval fit_range;
	object_init_ex(&fit_range, appkit_ce_CFRange);
	ZVAL_LONG(OBJ_PROP_NUM(Z_OBJ(fit_range), 0), (zend_long) fit.location);
	ZVAL_LONG(OBJ_PROP_NUM(Z_OBJ(fit_range), 1), (zend_long) fit.length);
	ZEND_TRY_ASSIGN_REF_TMP(fit_ref, &fit_range);
	appkit_return_size(return_value, NSMakeSize(size.width, size.height));
}

ZEND_METHOD(CTFrame, draw)
{
	zend_object *ctx_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(ctx_obj, appkit_ce_CGContext)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CTFrameDraw((CTFrameRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS)), (CGContextRef) APPKIT_CF(ctx_obj));
	APPKIT_END
}

ZEND_METHOD(CTFrame, getLineOrigins)
{
	zend_object *range_obj;
	zval *origins_ref;
	zend_long location, length;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(range_obj, appkit_ce_CFRange)
		Z_PARAM_ZVAL(origins_ref)
	ZEND_PARSE_PARAMETERS_END();

	/* Core Text reads a negative length as a huge count and writes past the buffer (SIGSEGV). */
	if (!APPKIT_PROBE_OFF("ctframe-line-origins-negative-length")) {
		NSRange range;
		if (!appkit_range_from(range_obj, 1, &range)) { /* binding:ctframe-line-origins-negative-length */
			RETURN_THROWS();
		}
		location = (zend_long) range.location;
		length = (zend_long) range.length;
	} else {
		location = zval_get_long(OBJ_PROP_NUM(range_obj, 0));
		length = zval_get_long(OBJ_PROP_NUM(range_obj, 1));
	}

	CTFrameRef frame = (CTFrameRef) APPKIT_CF(Z_OBJ_P(ZEND_THIS));
	zend_long lines = 0;
	APPKIT_BEGIN
		lines = (zend_long) CFArrayGetCount(CTFrameGetLines(frame));
	APPKIT_END

	/* Core Text writes one origin per line that exists in the range, and none past the last line. */
	zend_long available = location >= 0 && location < lines ? lines - location : 0;
	zend_long count = length == 0 ? available : (length < available ? length : available);
	if (count < 0) {
		count = 0;
	}
	CGPoint *points = ecalloc((size_t) (lines > count ? lines : count) + 1, sizeof(CGPoint));
	@autoreleasepool {
		@try {
			if (count > 0 || length < 0) {
				CTFrameGetLineOrigins(frame, CFRangeMake((CFIndex) location, (CFIndex) (length < 0 ? length : count)), points);
			}
		} @catch (NSException *appkit_exception) {
			/* APPKIT_END's translation, with the points given back first. */
			efree(points);
			appkit_throw_nsexception(appkit_exception);
			RETURN_THROWS();
		}
	}

	zval list;
	array_init_size(&list, (uint32_t) count);
	for (zend_long at = 0; at < count; at++) {
		zval point;
		appkit_return_point(&point, NSMakePoint(points[at].x, points[at].y));
		add_next_index_zval(&list, &point);
	}
	efree(points);
	ZEND_TRY_ASSIGN_REF_ARR(origins_ref, Z_ARR(list));
}

ZEND_METHOD(CGContext, setTextMatrix)
{
	zend_object *t_obj;
	CGAffineTransform t;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(t_obj, appkit_ce_CGAffineTransform)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_affine_from(t_obj, 1, &t)) {
		RETURN_THROWS();
	}

	APPKIT_BEGIN
		CGContextSetTextMatrix(THIS_CONTEXT, t);
	APPKIT_END
}

ZEND_METHOD(CGContext, setTextPosition)
{
	double x, y;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CGContextSetTextPosition(THIS_CONTEXT, (CGFloat) x, (CGFloat) y);
	APPKIT_END
}

ZEND_METHOD(CGContext, setTextDrawingMode)
{
	zend_object *mode;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(mode, appkit_ce_CGTextDrawingMode)
	ZEND_PARSE_PARAMETERS_END();

	APPKIT_BEGIN
		CGContextSetTextDrawingMode(THIS_CONTEXT, (CGTextDrawingMode) appkit_enum_value(mode, 0));
	APPKIT_END
}

ZEND_FUNCTION(vDSP_vfltu16)
{
	zend_long a, ia, c, ic, n;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(a)
		Z_PARAM_LONG(ia)
		Z_PARAM_LONG(c)
		Z_PARAM_LONG(ic)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();

	if (n > 0) {
		vDSP_vfltu16((const unsigned short *) (uintptr_t) a, (vDSP_Stride) ia, (float *) (uintptr_t) c, (vDSP_Stride) ic, (vDSP_Length) n);
	}
}

ZEND_FUNCTION(vDSP_vfixu16)
{
	zend_long a, ia, c, ic, n;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(a)
		Z_PARAM_LONG(ia)
		Z_PARAM_LONG(c)
		Z_PARAM_LONG(ic)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();

	if (n > 0) {
		vDSP_vfixu16((const float *) (uintptr_t) a, (vDSP_Stride) ia, (unsigned short *) (uintptr_t) c, (vDSP_Stride) ic, (vDSP_Length) n);
	}
}

ZEND_FUNCTION(vDSP_mmovD)
{
	zend_long a, c, m, n, ta, tc;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_LONG(a)
		Z_PARAM_LONG(c)
		Z_PARAM_LONG(m)
		Z_PARAM_LONG(n)
		Z_PARAM_LONG(ta)
		Z_PARAM_LONG(tc)
	ZEND_PARSE_PARAMETERS_END();

	if (m > 0 && n > 0) {
		vDSP_mmovD((const double *) (uintptr_t) a, (double *) (uintptr_t) c, (vDSP_Length) m, (vDSP_Length) n, (vDSP_Length) ta, (vDSP_Length) tc);
	}
}

ZEND_METHOD(CGContext, clipToRects)
{
	HashTable *rects_ht;
	zend_long count;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ARRAY_HT(rects_ht)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (count <= 0) {
		return;
	}

	CGRect *rects = safe_emalloc((size_t) count, sizeof(CGRect), 0);
	uint32_t i = 0;
	zval *val;
	ZEND_HASH_FOREACH_VAL(rects_ht, val) {
		if (i >= (uint32_t) count) {
			break;
		}
		if (Z_TYPE_P(val) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(val), appkit_ce_NSRect)) {
			efree(rects);
			zend_type_error("CGContext::clipToRects(): Argument #1 ($rects) must contain NSRect instances");
			RETURN_THROWS();
		}
		NSRect r;
		if (!appkit_rect_from(Z_OBJ_P(val), 1, &r)) {
			efree(rects);
			RETURN_THROWS();
		}
		rects[i++] = NSRectToCGRect(r);
	} ZEND_HASH_FOREACH_END();

	CGContextClipToRects(THIS_CONTEXT, rects, (size_t) i);
	efree(rects);
}

ZEND_METHOD(CGContext, clip)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextClip(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, eoClip)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextEOClip(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, clipToMask)
{
	zend_object *rect_obj, *mask_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
		Z_PARAM_OBJ_OF_CLASS(mask_obj, appkit_ce_CGImage)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextClipToMask(THIS_CONTEXT, NSRectToCGRect(rect), (CGImageRef) APPKIT_CF(mask_obj));
}

ZEND_METHOD(CGContext, concatCTM)
{
	zend_object *t_obj;
	CGAffineTransform t;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(t_obj, appkit_ce_CGAffineTransform)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_affine_from(t_obj, 1, &t)) {
		RETURN_THROWS();
	}

	CGContextConcatCTM(THIS_CONTEXT, t);
}

ZEND_METHOD(CGContext, setAlpha)
{
	double alpha;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetAlpha(THIS_CONTEXT, (CGFloat) alpha);
}

ZEND_METHOD(CGContext, drawTiledImage)
{
	zend_object *rect_obj, *image_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
		Z_PARAM_OBJ_OF_CLASS(image_obj, appkit_ce_CGImage)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextDrawTiledImage(THIS_CONTEXT, NSRectToCGRect(rect), (CGImageRef) APPKIT_CF(image_obj));
}

ZEND_METHOD(CGContext, setRGBStrokeColor)
{
	double red, green, blue, alpha;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_DOUBLE(red)
		Z_PARAM_DOUBLE(green)
		Z_PARAM_DOUBLE(blue)
		Z_PARAM_DOUBLE(alpha)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetRGBStrokeColor(THIS_CONTEXT, (CGFloat) red, (CGFloat) green, (CGFloat) blue, (CGFloat) alpha);
}

ZEND_METHOD(CGContext, setLineWidth)
{
	double width;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(width)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetLineWidth(THIS_CONTEXT, (CGFloat) width);
}

ZEND_METHOD(CGContext, setLineCap)
{
	zend_object *cap;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(cap, appkit_ce_CGLineCap)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetLineCap(THIS_CONTEXT, (CGLineCap) appkit_enum_value(cap, 0));
}

ZEND_METHOD(CGContext, setLineJoin)
{
	zend_object *join;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(join, appkit_ce_CGLineJoin)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetLineJoin(THIS_CONTEXT, (CGLineJoin) appkit_enum_value(join, 0));
}

ZEND_METHOD(CGContext, setMiterLimit)
{
	double limit;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_DOUBLE(limit)
	ZEND_PARSE_PARAMETERS_END();

	CGContextSetMiterLimit(THIS_CONTEXT, (CGFloat) limit);
}

ZEND_METHOD(CGContext, setLineDash)
{
	double phase;
	HashTable *lengths_ht;
	zend_long count;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_DOUBLE(phase)
		Z_PARAM_ARRAY_HT(lengths_ht)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	if (count <= 0) {
		CGContextSetLineDash(THIS_CONTEXT, (CGFloat) phase, NULL, 0);
		return;
	}

	CGFloat *lengths = safe_emalloc((size_t) count, sizeof(CGFloat), 0);
	uint32_t i = 0;
	zval *val;
	ZEND_HASH_FOREACH_VAL(lengths_ht, val) {
		if (i < (uint32_t) count) {
			lengths[i++] = (CGFloat) zval_get_double(val);
		}
	} ZEND_HASH_FOREACH_END();
	while (i < (uint32_t) count) {
		lengths[i++] = 0.0;
	}

	CGContextSetLineDash(THIS_CONTEXT, (CGFloat) phase, lengths, (size_t) count);
	efree(lengths);
}

ZEND_METHOD(CGContext, addPath)
{
	zend_object *path_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(path_obj, appkit_ce_CGPath)
	ZEND_PARSE_PARAMETERS_END();

	CGContextAddPath(THIS_CONTEXT, (CGPathRef) APPKIT_CF(path_obj));
}

ZEND_METHOD(CGContext, fillPath)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextFillPath(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, eoFillPath)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextEOFillPath(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, strokePath)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextStrokePath(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, replacePathWithStrokedPath)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextReplacePathWithStrokedPath(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, clearRect)
{
	zend_object *rect_obj;
	NSRect rect;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS(rect_obj, appkit_ce_NSRect)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_rect_from(rect_obj, 1, &rect)) {
		RETURN_THROWS();
	}

	CGContextClearRect(THIS_CONTEXT, NSRectToCGRect(rect));
}

ZEND_METHOD(CGContext, flush)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextFlush(THIS_CONTEXT);
}

ZEND_METHOD(CGContext, drawLinearGradient)
{
	zend_object *grad_obj, *start_obj, *end_obj;
	zend_long options;
	NSPoint start, end;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJ_OF_CLASS(grad_obj, appkit_ce_CGGradient)
		Z_PARAM_OBJ_OF_CLASS(start_obj, appkit_ce_NSPoint)
		Z_PARAM_OBJ_OF_CLASS(end_obj, appkit_ce_NSPoint)
		Z_PARAM_LONG(options)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_point_from(start_obj, 2, &start) || !appkit_point_from(end_obj, 3, &end)) {
		RETURN_THROWS();
	}

	CGContextDrawLinearGradient(THIS_CONTEXT, (CGGradientRef) APPKIT_CF(grad_obj), NSPointToCGPoint(start), NSPointToCGPoint(end), (CGGradientDrawingOptions) options);
}

ZEND_METHOD(CGContext, drawRadialGradient)
{
	zend_object *grad_obj, *start_obj, *end_obj;
	double start_r, end_r;
	zend_long options;
	NSPoint start, end;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJ_OF_CLASS(grad_obj, appkit_ce_CGGradient)
		Z_PARAM_OBJ_OF_CLASS(start_obj, appkit_ce_NSPoint)
		Z_PARAM_DOUBLE(start_r)
		Z_PARAM_OBJ_OF_CLASS(end_obj, appkit_ce_NSPoint)
		Z_PARAM_DOUBLE(end_r)
		Z_PARAM_LONG(options)
	ZEND_PARSE_PARAMETERS_END();
	if (!appkit_point_from(start_obj, 2, &start) || !appkit_point_from(end_obj, 4, &end)) {
		RETURN_THROWS();
	}

	CGContextDrawRadialGradient(THIS_CONTEXT, (CGGradientRef) APPKIT_CF(grad_obj), NSPointToCGPoint(start), (CGFloat) start_r, NSPointToCGPoint(end), (CGFloat) end_r, (CGGradientDrawingOptions) options);
}

ZEND_METHOD(CGContext, beginTransparencyLayer)
{
	zend_object *info_obj;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJ_OF_CLASS_OR_NULL(info_obj, appkit_ce_CFType)
	ZEND_PARSE_PARAMETERS_END();

	CGContextBeginTransparencyLayer(THIS_CONTEXT, info_obj != NULL ? (CFDictionaryRef) APPKIT_CF(info_obj) : NULL);
}

ZEND_METHOD(CGContext, endTransparencyLayer)
{
	ZEND_PARSE_PARAMETERS_NONE();
	CGContextEndTransparencyLayer(THIS_CONTEXT);
}

ZEND_METHOD(CGBitmapContext, createImage)
{
	ZEND_PARSE_PARAMETERS_NONE();
	appkit_return_created(return_value, CGBitmapContextCreateImage(THIS_CONTEXT));
}

