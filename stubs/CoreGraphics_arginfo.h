/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: a4aa89ccac5094a9aa8015fac81ad8b87ee20e2e */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_CTFontManagerCreateFontDescriptorsFromURL, 0, 1, IS_ARRAY, 1)
	ZEND_ARG_OBJ_INFO(0, fileURL, NSURL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_vDSP_vfltu16, 0, 5, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, A, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, IA, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, C, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, IC, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, N, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_vDSP_vfixu16 arginfo_vDSP_vfltu16

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_vDSP_mmovD, 0, 6, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, A, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, C, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, M, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, N, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, TA, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, TC, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CFData_create, 0, 3, CFData, 1)
	ZEND_ARG_OBJ_INFO(0, allocator, CFAllocator, 1)
	ZEND_ARG_TYPE_MASK(0, bytes, MAY_BE_STRING|MAY_BE_LONG, NULL)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CFData_createMutable, 0, 2, CFData, 1)
	ZEND_ARG_OBJ_INFO(0, allocator, CFAllocator, 1)
	ZEND_ARG_TYPE_INFO(0, capacity, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CFData_getLength, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CFData_getMutableBytePtr arginfo_class_CFData_getLength

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CFData_getBytes, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, range, CFRange, 0)
	ZEND_ARG_TYPE_INFO(1, buffer, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CFData_setLength, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_CFRange___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, location, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, length, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGDataProvider_createWithCFData, 0, 1, CGDataProvider, 1)
	ZEND_ARG_OBJ_INFO(0, data, CFData, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGDataProvider_createDirect, 0, 2, CGDataProvider, 1)
	ZEND_ARG_TYPE_INFO(0, address, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGDataProvider_createWithURL, 0, 1, CGDataProvider, 1)
	ZEND_ARG_OBJ_INFO(0, url, NSURL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGColorSpace_createWithName, 0, 1, CGColorSpace, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGColorSpace_copyICCData, 0, 0, CFData, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGImage_create, 0, 11, CGImage, 1)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bitsPerComponent, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bitsPerPixel, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bytesPerRow, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, space, CGColorSpace, 1)
	ZEND_ARG_TYPE_INFO(0, bitmapInfo, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, provider, CGDataProvider, 1)
	ZEND_ARG_TYPE_INFO(0, decode, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, shouldInterpolate, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, intent, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGImage_getWidth arginfo_class_CFData_getLength

#define arginfo_class_CGImage_getHeight arginfo_class_CFData_getLength

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGImage_createWithImageInRect, 0, 2, CGImage, 1)
	ZEND_ARG_OBJ_INFO(0, image, CGImage, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_CGAffineTransform___construct, 0, 0, 6)
	ZEND_ARG_TYPE_INFO(0, a, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, b, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, c, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, d, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGPath_createMutable, 0, 0, CGPath, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGPath_moveToPoint, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, m, CGAffineTransform, 1)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGPath_addLineToPoint arginfo_class_CGPath_moveToPoint

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGPath_addCurveToPoint, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, m, CGAffineTransform, 1)
	ZEND_ARG_TYPE_INFO(0, cp1x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cp1y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cp2x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cp2y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGPath_closeSubpath, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGGradient_createWithColorComponents, 0, 4, CGGradient, 1)
	ZEND_ARG_OBJ_INFO(0, space, CGColorSpace, 1)
	ZEND_ARG_TYPE_INFO(0, components, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, locations, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGFont_createWithDataProvider, 0, 1, CGFont, 1)
	ZEND_ARG_OBJ_INFO(0, provider, CGDataProvider, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFont_createWithGraphicsFont, 0, 4, CTFont, 1)
	ZEND_ARG_OBJ_INFO(0, graphicsFont, CGFont, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, CGAffineTransform, 1)
	ZEND_ARG_OBJ_INFO(0, attributes, CFType, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CTFont_drawGlyphs, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, glyphs, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, positions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, context, CGContext, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFont_createWithFontDescriptor, 0, 3, CTFont, 1)
	ZEND_ARG_OBJ_INFO(0, descriptor, CTFontDescriptor, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, CGAffineTransform, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFont_copyFontDescriptor, 0, 0, CTFontDescriptor, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTLine_createWithAttributedString, 0, 1, CTLine, 1)
	ZEND_ARG_OBJ_INFO(0, attrString, NSAttributedString, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CTLine_getTypographicBounds, 0, 3, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(1, ascent, IS_DOUBLE, 1)
	ZEND_ARG_TYPE_INFO(1, descent, IS_DOUBLE, 1)
	ZEND_ARG_TYPE_INFO(1, leading, IS_DOUBLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CTLine_getGlyphCount arginfo_class_CFData_getLength

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CTLine_draw, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, context, CGContext, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFramesetter_createWithAttributedString, 0, 1, CTFramesetter, 1)
	ZEND_ARG_OBJ_INFO(0, attrString, NSAttributedString, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFramesetter_createFrame, 0, 3, CTFrame, 1)
	ZEND_ARG_OBJ_INFO(0, stringRange, CFRange, 0)
	ZEND_ARG_OBJ_INFO(0, path, CGPath, 0)
	ZEND_ARG_TYPE_INFO(0, frameAttributes, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CTFramesetter_suggestFrameSizeWithConstraints, 0, 4, NSSize, 0)
	ZEND_ARG_OBJ_INFO(0, stringRange, CFRange, 0)
	ZEND_ARG_TYPE_INFO(0, frameAttributes, IS_ARRAY, 1)
	ZEND_ARG_OBJ_INFO(0, constraints, NSSize, 0)
	ZEND_ARG_OBJ_INFO(1, fitRange, CFRange, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CTFrame_getLineOrigins, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, range, CFRange, 0)
	ZEND_ARG_TYPE_INFO(1, origins, IS_ARRAY, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CTFrame_draw arginfo_class_CTLine_draw

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setBlendMode, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, mode, CGBlendMode, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_saveGState arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_restoreGState arginfo_class_CGPath_closeSubpath

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_clipToRect, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_clipToRects, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, rects, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_clip arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_eoClip arginfo_class_CGPath_closeSubpath

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_clipToMask, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, mask, CGImage, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_translateCTM, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_scaleCTM, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, sx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sy, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_concatCTM, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, transform, CGAffineTransform, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setAlpha, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setInterpolationQuality, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, quality, CGInterpolationQuality, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGContext_getInterpolationQuality, 0, 0, CGInterpolationQuality, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setTextMatrix, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, t, CGAffineTransform, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setTextPosition, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setTextDrawingMode, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, mode, CGTextDrawingMode, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_drawImage, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, rect, NSRect, 0)
	ZEND_ARG_OBJ_INFO(0, image, CGImage, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_drawTiledImage arginfo_class_CGContext_drawImage

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setRGBFillColor, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, red, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, green, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, blue, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, alpha, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_setRGBStrokeColor arginfo_class_CGContext_setRGBFillColor

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setLineWidth, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setLineCap, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, cap, CGLineCap, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setLineJoin, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, join, CGLineJoin, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setMiterLimit, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, limit, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_setLineDash, 0, 3, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, phase, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, lengths, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_addPath, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, CGPath, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_fillPath arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_eoFillPath arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_strokePath arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_replacePathWithStrokedPath arginfo_class_CGPath_closeSubpath

#define arginfo_class_CGContext_fillRect arginfo_class_CGContext_clipToRect

#define arginfo_class_CGContext_clearRect arginfo_class_CGContext_clipToRect

#define arginfo_class_CGContext_flush arginfo_class_CGPath_closeSubpath

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_drawLinearGradient, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, gradient, CGGradient, 0)
	ZEND_ARG_OBJ_INFO(0, startPoint, NSPoint, 0)
	ZEND_ARG_OBJ_INFO(0, endPoint, NSPoint, 0)
	ZEND_ARG_TYPE_INFO(0, options, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_drawRadialGradient, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, gradient, CGGradient, 0)
	ZEND_ARG_OBJ_INFO(0, startCenter, NSPoint, 0)
	ZEND_ARG_TYPE_INFO(0, startRadius, IS_DOUBLE, 0)
	ZEND_ARG_OBJ_INFO(0, endCenter, NSPoint, 0)
	ZEND_ARG_TYPE_INFO(0, endRadius, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, options, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_CGContext_beginTransparencyLayer, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, auxiliaryInfo, CFType, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_CGContext_endTransparencyLayer arginfo_class_CGPath_closeSubpath

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGBitmapContext_create, 0, 7, CGBitmapContext, 1)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bitsPerComponent, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bytesPerRow, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, space, CGColorSpace, 1)
	ZEND_ARG_TYPE_INFO(0, bitmapInfo, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_CGBitmapContext_getData arginfo_class_CFData_getLength

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_CGBitmapContext_createImage, 0, 0, CGImage, 1)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(CTFontManagerCreateFontDescriptorsFromURL);
ZEND_FUNCTION(vDSP_vfltu16);
ZEND_FUNCTION(vDSP_vfixu16);
ZEND_FUNCTION(vDSP_mmovD);
ZEND_METHOD(CFData, create);
ZEND_METHOD(CFData, createMutable);
ZEND_METHOD(CFData, getLength);
ZEND_METHOD(CFData, getMutableBytePtr);
ZEND_METHOD(CFData, getBytes);
ZEND_METHOD(CFData, setLength);
ZEND_METHOD(CFRange, __construct);
ZEND_METHOD(CGDataProvider, createWithCFData);
ZEND_METHOD(CGDataProvider, createDirect);
ZEND_METHOD(CGDataProvider, createWithURL);
ZEND_METHOD(CGColorSpace, createWithName);
ZEND_METHOD(CGColorSpace, copyICCData);
ZEND_METHOD(CGImage, create);
ZEND_METHOD(CGImage, getWidth);
ZEND_METHOD(CGImage, getHeight);
ZEND_METHOD(CGImage, createWithImageInRect);
ZEND_METHOD(CGAffineTransform, __construct);
ZEND_METHOD(CGPath, createMutable);
ZEND_METHOD(CGPath, moveToPoint);
ZEND_METHOD(CGPath, addLineToPoint);
ZEND_METHOD(CGPath, addCurveToPoint);
ZEND_METHOD(CGPath, closeSubpath);
ZEND_METHOD(CGGradient, createWithColorComponents);
ZEND_METHOD(CGFont, createWithDataProvider);
ZEND_METHOD(CTFont, createWithGraphicsFont);
ZEND_METHOD(CTFont, drawGlyphs);
ZEND_METHOD(CTFont, createWithFontDescriptor);
ZEND_METHOD(CTFont, copyFontDescriptor);
ZEND_METHOD(CTLine, createWithAttributedString);
ZEND_METHOD(CTLine, getTypographicBounds);
ZEND_METHOD(CTLine, getGlyphCount);
ZEND_METHOD(CTLine, draw);
ZEND_METHOD(CTFramesetter, createWithAttributedString);
ZEND_METHOD(CTFramesetter, createFrame);
ZEND_METHOD(CTFramesetter, suggestFrameSizeWithConstraints);
ZEND_METHOD(CTFrame, getLineOrigins);
ZEND_METHOD(CTFrame, draw);
ZEND_METHOD(CGContext, setBlendMode);
ZEND_METHOD(CGContext, saveGState);
ZEND_METHOD(CGContext, restoreGState);
ZEND_METHOD(CGContext, clipToRect);
ZEND_METHOD(CGContext, clipToRects);
ZEND_METHOD(CGContext, clip);
ZEND_METHOD(CGContext, eoClip);
ZEND_METHOD(CGContext, clipToMask);
ZEND_METHOD(CGContext, translateCTM);
ZEND_METHOD(CGContext, scaleCTM);
ZEND_METHOD(CGContext, concatCTM);
ZEND_METHOD(CGContext, setAlpha);
ZEND_METHOD(CGContext, setInterpolationQuality);
ZEND_METHOD(CGContext, getInterpolationQuality);
ZEND_METHOD(CGContext, setTextMatrix);
ZEND_METHOD(CGContext, setTextPosition);
ZEND_METHOD(CGContext, setTextDrawingMode);
ZEND_METHOD(CGContext, drawImage);
ZEND_METHOD(CGContext, drawTiledImage);
ZEND_METHOD(CGContext, setRGBFillColor);
ZEND_METHOD(CGContext, setRGBStrokeColor);
ZEND_METHOD(CGContext, setLineWidth);
ZEND_METHOD(CGContext, setLineCap);
ZEND_METHOD(CGContext, setLineJoin);
ZEND_METHOD(CGContext, setMiterLimit);
ZEND_METHOD(CGContext, setLineDash);
ZEND_METHOD(CGContext, addPath);
ZEND_METHOD(CGContext, fillPath);
ZEND_METHOD(CGContext, eoFillPath);
ZEND_METHOD(CGContext, strokePath);
ZEND_METHOD(CGContext, replacePathWithStrokedPath);
ZEND_METHOD(CGContext, fillRect);
ZEND_METHOD(CGContext, clearRect);
ZEND_METHOD(CGContext, flush);
ZEND_METHOD(CGContext, drawLinearGradient);
ZEND_METHOD(CGContext, drawRadialGradient);
ZEND_METHOD(CGContext, beginTransparencyLayer);
ZEND_METHOD(CGContext, endTransparencyLayer);
ZEND_METHOD(CGBitmapContext, create);
ZEND_METHOD(CGBitmapContext, getData);
ZEND_METHOD(CGBitmapContext, createImage);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(CTFontManagerCreateFontDescriptorsFromURL, arginfo_CTFontManagerCreateFontDescriptorsFromURL)
	ZEND_FE(vDSP_vfltu16, arginfo_vDSP_vfltu16)
	ZEND_FE(vDSP_vfixu16, arginfo_vDSP_vfixu16)
	ZEND_FE(vDSP_mmovD, arginfo_vDSP_mmovD)
	ZEND_FE_END
};

static const zend_function_entry class_CFData_methods[] = {
	ZEND_ME(CFData, create, arginfo_class_CFData_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CFData, createMutable, arginfo_class_CFData_createMutable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CFData, getLength, arginfo_class_CFData_getLength, ZEND_ACC_PUBLIC)
	ZEND_ME(CFData, getMutableBytePtr, arginfo_class_CFData_getMutableBytePtr, ZEND_ACC_PUBLIC)
	ZEND_ME(CFData, getBytes, arginfo_class_CFData_getBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(CFData, setLength, arginfo_class_CFData_setLength, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CFRange_methods[] = {
	ZEND_ME(CFRange, __construct, arginfo_class_CFRange___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGDataProvider_methods[] = {
	ZEND_ME(CGDataProvider, createWithCFData, arginfo_class_CGDataProvider_createWithCFData, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGDataProvider, createDirect, arginfo_class_CGDataProvider_createDirect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGDataProvider, createWithURL, arginfo_class_CGDataProvider_createWithURL, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGColorSpace_methods[] = {
	ZEND_ME(CGColorSpace, createWithName, arginfo_class_CGColorSpace_createWithName, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGColorSpace, copyICCData, arginfo_class_CGColorSpace_copyICCData, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGImage_methods[] = {
	ZEND_ME(CGImage, create, arginfo_class_CGImage_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGImage, getWidth, arginfo_class_CGImage_getWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(CGImage, getHeight, arginfo_class_CGImage_getHeight, ZEND_ACC_PUBLIC)
	ZEND_ME(CGImage, createWithImageInRect, arginfo_class_CGImage_createWithImageInRect, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGAffineTransform_methods[] = {
	ZEND_ME(CGAffineTransform, __construct, arginfo_class_CGAffineTransform___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGPath_methods[] = {
	ZEND_ME(CGPath, createMutable, arginfo_class_CGPath_createMutable, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGPath, moveToPoint, arginfo_class_CGPath_moveToPoint, ZEND_ACC_PUBLIC)
	ZEND_ME(CGPath, addLineToPoint, arginfo_class_CGPath_addLineToPoint, ZEND_ACC_PUBLIC)
	ZEND_ME(CGPath, addCurveToPoint, arginfo_class_CGPath_addCurveToPoint, ZEND_ACC_PUBLIC)
	ZEND_ME(CGPath, closeSubpath, arginfo_class_CGPath_closeSubpath, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGGradient_methods[] = {
	ZEND_ME(CGGradient, createWithColorComponents, arginfo_class_CGGradient_createWithColorComponents, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGFont_methods[] = {
	ZEND_ME(CGFont, createWithDataProvider, arginfo_class_CGFont_createWithDataProvider, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_CTFont_methods[] = {
	ZEND_ME(CTFont, createWithGraphicsFont, arginfo_class_CTFont_createWithGraphicsFont, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CTFont, drawGlyphs, arginfo_class_CTFont_drawGlyphs, ZEND_ACC_PUBLIC)
	ZEND_ME(CTFont, createWithFontDescriptor, arginfo_class_CTFont_createWithFontDescriptor, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CTFont, copyFontDescriptor, arginfo_class_CTFont_copyFontDescriptor, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CTLine_methods[] = {
	ZEND_ME(CTLine, createWithAttributedString, arginfo_class_CTLine_createWithAttributedString, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CTLine, getTypographicBounds, arginfo_class_CTLine_getTypographicBounds, ZEND_ACC_PUBLIC)
	ZEND_ME(CTLine, getGlyphCount, arginfo_class_CTLine_getGlyphCount, ZEND_ACC_PUBLIC)
	ZEND_ME(CTLine, draw, arginfo_class_CTLine_draw, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CTFramesetter_methods[] = {
	ZEND_ME(CTFramesetter, createWithAttributedString, arginfo_class_CTFramesetter_createWithAttributedString, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CTFramesetter, createFrame, arginfo_class_CTFramesetter_createFrame, ZEND_ACC_PUBLIC)
	ZEND_ME(CTFramesetter, suggestFrameSizeWithConstraints, arginfo_class_CTFramesetter_suggestFrameSizeWithConstraints, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CTFrame_methods[] = {
	ZEND_ME(CTFrame, getLineOrigins, arginfo_class_CTFrame_getLineOrigins, ZEND_ACC_PUBLIC)
	ZEND_ME(CTFrame, draw, arginfo_class_CTFrame_draw, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGContext_methods[] = {
	ZEND_ME(CGContext, setBlendMode, arginfo_class_CGContext_setBlendMode, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, saveGState, arginfo_class_CGContext_saveGState, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, restoreGState, arginfo_class_CGContext_restoreGState, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, clipToRect, arginfo_class_CGContext_clipToRect, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, clipToRects, arginfo_class_CGContext_clipToRects, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, clip, arginfo_class_CGContext_clip, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, eoClip, arginfo_class_CGContext_eoClip, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, clipToMask, arginfo_class_CGContext_clipToMask, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, translateCTM, arginfo_class_CGContext_translateCTM, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, scaleCTM, arginfo_class_CGContext_scaleCTM, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, concatCTM, arginfo_class_CGContext_concatCTM, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setAlpha, arginfo_class_CGContext_setAlpha, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setInterpolationQuality, arginfo_class_CGContext_setInterpolationQuality, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, getInterpolationQuality, arginfo_class_CGContext_getInterpolationQuality, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setTextMatrix, arginfo_class_CGContext_setTextMatrix, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setTextPosition, arginfo_class_CGContext_setTextPosition, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setTextDrawingMode, arginfo_class_CGContext_setTextDrawingMode, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, drawImage, arginfo_class_CGContext_drawImage, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, drawTiledImage, arginfo_class_CGContext_drawTiledImage, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setRGBFillColor, arginfo_class_CGContext_setRGBFillColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setRGBStrokeColor, arginfo_class_CGContext_setRGBStrokeColor, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setLineWidth, arginfo_class_CGContext_setLineWidth, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setLineCap, arginfo_class_CGContext_setLineCap, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setLineJoin, arginfo_class_CGContext_setLineJoin, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setMiterLimit, arginfo_class_CGContext_setMiterLimit, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, setLineDash, arginfo_class_CGContext_setLineDash, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, addPath, arginfo_class_CGContext_addPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, fillPath, arginfo_class_CGContext_fillPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, eoFillPath, arginfo_class_CGContext_eoFillPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, strokePath, arginfo_class_CGContext_strokePath, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, replacePathWithStrokedPath, arginfo_class_CGContext_replacePathWithStrokedPath, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, fillRect, arginfo_class_CGContext_fillRect, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, clearRect, arginfo_class_CGContext_clearRect, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, flush, arginfo_class_CGContext_flush, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, drawLinearGradient, arginfo_class_CGContext_drawLinearGradient, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, drawRadialGradient, arginfo_class_CGContext_drawRadialGradient, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, beginTransparencyLayer, arginfo_class_CGContext_beginTransparencyLayer, ZEND_ACC_PUBLIC)
	ZEND_ME(CGContext, endTransparencyLayer, arginfo_class_CGContext_endTransparencyLayer, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_CGBitmapContext_methods[] = {
	ZEND_ME(CGBitmapContext, create, arginfo_class_CGBitmapContext_create, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(CGBitmapContext, getData, arginfo_class_CGBitmapContext_getData, ZEND_ACC_PUBLIC)
	ZEND_ME(CGBitmapContext, createImage, arginfo_class_CGBitmapContext_createImage, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static void register_CoreGraphics_symbols(int module_number)
{
	REGISTER_STRING_CONSTANT("kCGColorSpaceSRGB", appkit_cfstring_constant(kCGColorSpaceSRGB), CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaNone", kCGImageAlphaNone, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaPremultipliedLast", kCGImageAlphaPremultipliedLast, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaPremultipliedFirst", kCGImageAlphaPremultipliedFirst, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaLast", kCGImageAlphaLast, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaFirst", kCGImageAlphaFirst, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaNoneSkipLast", kCGImageAlphaNoneSkipLast, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGImageAlphaNoneSkipFirst", kCGImageAlphaNoneSkipFirst, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGBitmapByteOrderDefault", kCGBitmapByteOrderDefault, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGBitmapByteOrder32Little", kCGBitmapByteOrder32Little, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGBitmapByteOrder32Big", kCGBitmapByteOrder32Big, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGRenderingIntentDefault", kCGRenderingIntentDefault, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorSuccess", kCGErrorSuccess, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorFailure", kCGErrorFailure, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorIllegalArgument", kCGErrorIllegalArgument, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorInvalidConnection", kCGErrorInvalidConnection, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorInvalidContext", kCGErrorInvalidContext, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorCannotComplete", kCGErrorCannotComplete, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorNotImplemented", kCGErrorNotImplemented, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorRangeCheck", kCGErrorRangeCheck, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorTypeCheck", kCGErrorTypeCheck, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorInvalidOperation", kCGErrorInvalidOperation, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGErrorNoneAvailable", kCGErrorNoneAvailable, CONST_PERSISTENT);
	REGISTER_STRING_CONSTANT("kCTForegroundColorFromContextAttributeName", appkit_cfstring_constant(kCTForegroundColorFromContextAttributeName), CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGGradientDrawsBeforeStartLocation", kCGGradientDrawsBeforeStartLocation, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("kCGGradientDrawsAfterEndLocation", kCGGradientDrawsAfterEndLocation, CONST_PERSISTENT);
}

static zend_class_entry *register_class_CGTextDrawingMode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CGTextDrawingMode", IS_LONG, NULL);

	zval enum_case_FILL_value;
	ZVAL_LONG(&enum_case_FILL_value, 0);
	zend_enum_add_case_cstr(class_entry, "FILL", &enum_case_FILL_value);

	zval enum_case_STROKE_value;
	ZVAL_LONG(&enum_case_STROKE_value, 1);
	zend_enum_add_case_cstr(class_entry, "STROKE", &enum_case_STROKE_value);

	zval enum_case_FILL_STROKE_value;
	ZVAL_LONG(&enum_case_FILL_STROKE_value, 2);
	zend_enum_add_case_cstr(class_entry, "FILL_STROKE", &enum_case_FILL_STROKE_value);

	zval enum_case_INVISIBLE_value;
	ZVAL_LONG(&enum_case_INVISIBLE_value, 3);
	zend_enum_add_case_cstr(class_entry, "INVISIBLE", &enum_case_INVISIBLE_value);

	zval enum_case_FILL_CLIP_value;
	ZVAL_LONG(&enum_case_FILL_CLIP_value, 4);
	zend_enum_add_case_cstr(class_entry, "FILL_CLIP", &enum_case_FILL_CLIP_value);

	zval enum_case_STROKE_CLIP_value;
	ZVAL_LONG(&enum_case_STROKE_CLIP_value, 5);
	zend_enum_add_case_cstr(class_entry, "STROKE_CLIP", &enum_case_STROKE_CLIP_value);

	zval enum_case_FILL_STROKE_CLIP_value;
	ZVAL_LONG(&enum_case_FILL_STROKE_CLIP_value, 6);
	zend_enum_add_case_cstr(class_entry, "FILL_STROKE_CLIP", &enum_case_FILL_STROKE_CLIP_value);

	zval enum_case_CLIP_value;
	ZVAL_LONG(&enum_case_CLIP_value, 7);
	zend_enum_add_case_cstr(class_entry, "CLIP", &enum_case_CLIP_value);

	return class_entry;
}

static zend_class_entry *register_class_CGInterpolationQuality(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CGInterpolationQuality", IS_LONG, NULL);

	zval enum_case_DEFAULT_value;
	ZVAL_LONG(&enum_case_DEFAULT_value, 0);
	zend_enum_add_case_cstr(class_entry, "DEFAULT", &enum_case_DEFAULT_value);

	zval enum_case_NONE_value;
	ZVAL_LONG(&enum_case_NONE_value, 1);
	zend_enum_add_case_cstr(class_entry, "NONE", &enum_case_NONE_value);

	zval enum_case_LOW_value;
	ZVAL_LONG(&enum_case_LOW_value, 2);
	zend_enum_add_case_cstr(class_entry, "LOW", &enum_case_LOW_value);

	zval enum_case_HIGH_value;
	ZVAL_LONG(&enum_case_HIGH_value, 3);
	zend_enum_add_case_cstr(class_entry, "HIGH", &enum_case_HIGH_value);

	zval enum_case_MEDIUM_value;
	ZVAL_LONG(&enum_case_MEDIUM_value, 4);
	zend_enum_add_case_cstr(class_entry, "MEDIUM", &enum_case_MEDIUM_value);

	return class_entry;
}

static zend_class_entry *register_class_CGBlendMode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CGBlendMode", IS_LONG, NULL);

	zval enum_case_NORMAL_value;
	ZVAL_LONG(&enum_case_NORMAL_value, 0);
	zend_enum_add_case_cstr(class_entry, "NORMAL", &enum_case_NORMAL_value);

	zval enum_case_MULTIPLY_value;
	ZVAL_LONG(&enum_case_MULTIPLY_value, 1);
	zend_enum_add_case_cstr(class_entry, "MULTIPLY", &enum_case_MULTIPLY_value);

	zval enum_case_SCREEN_value;
	ZVAL_LONG(&enum_case_SCREEN_value, 2);
	zend_enum_add_case_cstr(class_entry, "SCREEN", &enum_case_SCREEN_value);

	zval enum_case_OVERLAY_value;
	ZVAL_LONG(&enum_case_OVERLAY_value, 3);
	zend_enum_add_case_cstr(class_entry, "OVERLAY", &enum_case_OVERLAY_value);

	zval enum_case_DARKEN_value;
	ZVAL_LONG(&enum_case_DARKEN_value, 4);
	zend_enum_add_case_cstr(class_entry, "DARKEN", &enum_case_DARKEN_value);

	zval enum_case_LIGHTEN_value;
	ZVAL_LONG(&enum_case_LIGHTEN_value, 5);
	zend_enum_add_case_cstr(class_entry, "LIGHTEN", &enum_case_LIGHTEN_value);

	zval enum_case_COLOR_DODGE_value;
	ZVAL_LONG(&enum_case_COLOR_DODGE_value, 6);
	zend_enum_add_case_cstr(class_entry, "COLOR_DODGE", &enum_case_COLOR_DODGE_value);

	zval enum_case_COLOR_BURN_value;
	ZVAL_LONG(&enum_case_COLOR_BURN_value, 7);
	zend_enum_add_case_cstr(class_entry, "COLOR_BURN", &enum_case_COLOR_BURN_value);

	zval enum_case_SOFT_LIGHT_value;
	ZVAL_LONG(&enum_case_SOFT_LIGHT_value, 8);
	zend_enum_add_case_cstr(class_entry, "SOFT_LIGHT", &enum_case_SOFT_LIGHT_value);

	zval enum_case_HARD_LIGHT_value;
	ZVAL_LONG(&enum_case_HARD_LIGHT_value, 9);
	zend_enum_add_case_cstr(class_entry, "HARD_LIGHT", &enum_case_HARD_LIGHT_value);

	zval enum_case_DIFFERENCE_value;
	ZVAL_LONG(&enum_case_DIFFERENCE_value, 10);
	zend_enum_add_case_cstr(class_entry, "DIFFERENCE", &enum_case_DIFFERENCE_value);

	zval enum_case_EXCLUSION_value;
	ZVAL_LONG(&enum_case_EXCLUSION_value, 11);
	zend_enum_add_case_cstr(class_entry, "EXCLUSION", &enum_case_EXCLUSION_value);

	zval enum_case_HUE_value;
	ZVAL_LONG(&enum_case_HUE_value, 12);
	zend_enum_add_case_cstr(class_entry, "HUE", &enum_case_HUE_value);

	zval enum_case_SATURATION_value;
	ZVAL_LONG(&enum_case_SATURATION_value, 13);
	zend_enum_add_case_cstr(class_entry, "SATURATION", &enum_case_SATURATION_value);

	zval enum_case_COLOR_value;
	ZVAL_LONG(&enum_case_COLOR_value, 14);
	zend_enum_add_case_cstr(class_entry, "COLOR", &enum_case_COLOR_value);

	zval enum_case_LUMINOSITY_value;
	ZVAL_LONG(&enum_case_LUMINOSITY_value, 15);
	zend_enum_add_case_cstr(class_entry, "LUMINOSITY", &enum_case_LUMINOSITY_value);

	zval enum_case_CLEAR_value;
	ZVAL_LONG(&enum_case_CLEAR_value, 16);
	zend_enum_add_case_cstr(class_entry, "CLEAR", &enum_case_CLEAR_value);

	zval enum_case_COPY_value;
	ZVAL_LONG(&enum_case_COPY_value, 17);
	zend_enum_add_case_cstr(class_entry, "COPY", &enum_case_COPY_value);

	zval enum_case_SOURCE_IN_value;
	ZVAL_LONG(&enum_case_SOURCE_IN_value, 18);
	zend_enum_add_case_cstr(class_entry, "SOURCE_IN", &enum_case_SOURCE_IN_value);

	zval enum_case_SOURCE_OUT_value;
	ZVAL_LONG(&enum_case_SOURCE_OUT_value, 19);
	zend_enum_add_case_cstr(class_entry, "SOURCE_OUT", &enum_case_SOURCE_OUT_value);

	zval enum_case_SOURCE_ATOP_value;
	ZVAL_LONG(&enum_case_SOURCE_ATOP_value, 20);
	zend_enum_add_case_cstr(class_entry, "SOURCE_ATOP", &enum_case_SOURCE_ATOP_value);

	zval enum_case_DESTINATION_OVER_value;
	ZVAL_LONG(&enum_case_DESTINATION_OVER_value, 21);
	zend_enum_add_case_cstr(class_entry, "DESTINATION_OVER", &enum_case_DESTINATION_OVER_value);

	zval enum_case_DESTINATION_IN_value;
	ZVAL_LONG(&enum_case_DESTINATION_IN_value, 22);
	zend_enum_add_case_cstr(class_entry, "DESTINATION_IN", &enum_case_DESTINATION_IN_value);

	zval enum_case_DESTINATION_OUT_value;
	ZVAL_LONG(&enum_case_DESTINATION_OUT_value, 23);
	zend_enum_add_case_cstr(class_entry, "DESTINATION_OUT", &enum_case_DESTINATION_OUT_value);

	zval enum_case_DESTINATION_ATOP_value;
	ZVAL_LONG(&enum_case_DESTINATION_ATOP_value, 24);
	zend_enum_add_case_cstr(class_entry, "DESTINATION_ATOP", &enum_case_DESTINATION_ATOP_value);

	zval enum_case_XOR_value;
	ZVAL_LONG(&enum_case_XOR_value, 25);
	zend_enum_add_case_cstr(class_entry, "XOR", &enum_case_XOR_value);

	zval enum_case_PLUS_DARKER_value;
	ZVAL_LONG(&enum_case_PLUS_DARKER_value, 26);
	zend_enum_add_case_cstr(class_entry, "PLUS_DARKER", &enum_case_PLUS_DARKER_value);

	zval enum_case_PLUS_LIGHTER_value;
	ZVAL_LONG(&enum_case_PLUS_LIGHTER_value, 27);
	zend_enum_add_case_cstr(class_entry, "PLUS_LIGHTER", &enum_case_PLUS_LIGHTER_value);

	return class_entry;
}

static zend_class_entry *register_class_CFData(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CFData", class_CFData_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CFRange(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CFRange", class_CFRange_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_location_default_value;
	ZVAL_UNDEF(&property_location_default_value);
	zend_string *property_location_name = zend_string_init("location", sizeof("location") - 1, 1);
	zend_declare_typed_property(class_entry, property_location_name, &property_location_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_location_name);

	zval property_length_default_value;
	ZVAL_UNDEF(&property_length_default_value);
	zend_string *property_length_name = zend_string_init("length", sizeof("length") - 1, 1);
	zend_declare_typed_property(class_entry, property_length_name, &property_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_length_name);

	return class_entry;
}

static zend_class_entry *register_class_CGDataProvider(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGDataProvider", class_CGDataProvider_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGColorSpace(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGColorSpace", class_CGColorSpace_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGColor(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGColor", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGImage(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGImage", class_CGImage_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGLineCap(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CGLineCap", IS_LONG, NULL);

	zval enum_case_BUTT_value;
	ZVAL_LONG(&enum_case_BUTT_value, 0);
	zend_enum_add_case_cstr(class_entry, "BUTT", &enum_case_BUTT_value);

	zval enum_case_ROUND_value;
	ZVAL_LONG(&enum_case_ROUND_value, 1);
	zend_enum_add_case_cstr(class_entry, "ROUND", &enum_case_ROUND_value);

	zval enum_case_SQUARE_value;
	ZVAL_LONG(&enum_case_SQUARE_value, 2);
	zend_enum_add_case_cstr(class_entry, "SQUARE", &enum_case_SQUARE_value);

	return class_entry;
}

static zend_class_entry *register_class_CGLineJoin(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("CGLineJoin", IS_LONG, NULL);

	zval enum_case_MITER_value;
	ZVAL_LONG(&enum_case_MITER_value, 0);
	zend_enum_add_case_cstr(class_entry, "MITER", &enum_case_MITER_value);

	zval enum_case_ROUND_value;
	ZVAL_LONG(&enum_case_ROUND_value, 1);
	zend_enum_add_case_cstr(class_entry, "ROUND", &enum_case_ROUND_value);

	zval enum_case_BEVEL_value;
	ZVAL_LONG(&enum_case_BEVEL_value, 2);
	zend_enum_add_case_cstr(class_entry, "BEVEL", &enum_case_BEVEL_value);

	return class_entry;
}

static zend_class_entry *register_class_CGAffineTransform(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGAffineTransform", class_CGAffineTransform_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_a_default_value;
	ZVAL_UNDEF(&property_a_default_value);
	zend_string *property_a_name = zend_string_init("a", sizeof("a") - 1, 1);
	zend_declare_typed_property(class_entry, property_a_name, &property_a_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_a_name);

	zval property_b_default_value;
	ZVAL_UNDEF(&property_b_default_value);
	zend_string *property_b_name = zend_string_init("b", sizeof("b") - 1, 1);
	zend_declare_typed_property(class_entry, property_b_name, &property_b_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_b_name);

	zval property_c_default_value;
	ZVAL_UNDEF(&property_c_default_value);
	zend_string *property_c_name = zend_string_init("c", sizeof("c") - 1, 1);
	zend_declare_typed_property(class_entry, property_c_name, &property_c_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_c_name);

	zval property_d_default_value;
	ZVAL_UNDEF(&property_d_default_value);
	zend_string *property_d_name = zend_string_init("d", sizeof("d") - 1, 1);
	zend_declare_typed_property(class_entry, property_d_name, &property_d_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_d_name);

	zval property_tx_default_value;
	ZVAL_UNDEF(&property_tx_default_value);
	zend_string *property_tx_name = zend_string_init("tx", sizeof("tx") - 1, 1);
	zend_declare_typed_property(class_entry, property_tx_name, &property_tx_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_tx_name);

	zval property_ty_default_value;
	ZVAL_UNDEF(&property_ty_default_value);
	zend_string *property_ty_name = zend_string_init("ty", sizeof("ty") - 1, 1);
	zend_declare_typed_property(class_entry, property_ty_name, &property_ty_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_ty_name);

	return class_entry;
}

static zend_class_entry *register_class_CGPath(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGPath", class_CGPath_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGGradient(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGGradient", class_CGGradient_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGFont(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGFont", class_CGFont_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CTFont(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CTFont", class_CTFont_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CTFontDescriptor(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CTFontDescriptor", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CTLine(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CTLine", class_CTLine_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CTFramesetter(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CTFramesetter", class_CTFramesetter_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CTFrame(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CTFrame", class_CTFrame_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGContext(zend_class_entry *class_entry_CFType)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGContext", class_CGContext_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CFType, ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}

static zend_class_entry *register_class_CGBitmapContext(zend_class_entry *class_entry_CGContext)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "CGBitmapContext", class_CGBitmapContext_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_CGContext, ZEND_ACC_FINAL|ZEND_ACC_NOT_SERIALIZABLE);

	return class_entry;
}
