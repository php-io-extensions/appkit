<?php

declare(strict_types=1);

beforeEach(function (): void {
    $this->app = NSApplication::sharedApplication();
});

it('fires a button action into PHP and reads its state', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    $button = NSButton::buttonWithTitleTargetAction('Go', $target, ObjCTarget::ACTION);
    $button->setButtonType(NSButtonType::PUSH_ON_PUSH_OFF);
    $button->setState(NSControlStateValue::ON);
    $button->performClick(null);

    expect($hits)->toBe(1)
        ->and($button->title())->toBe('Go')
        ->and($button->state())->toBe(NSControlStateValue::OFF)
        ->and($button->isEnabled())->toBeTrue()
        ->and($button->target())->toBe($target)
        ->and($button->action())->toBe('action:');

    $button->setTarget(null);
    $button->setAction(null);
    expect($button->target())->toBeNull()
        ->and($button->action())->toBeNull();
});

it('keeps a button key equivalent', function (): void {
    $button = NSButton::buttonWithTitleTargetAction('OK', null, null);
    $button->setKeyEquivalent("\r");

    expect($button->keyEquivalent())->toBe("\r");
});

it('reads whether a view or a view above it is hidden', function (): void {
    $outer = NSView::initWithFrame(new NSRect(0, 0, 100, 100));
    $inner = NSView::initWithFrame(new NSRect(0, 0, 10, 10));
    $outer->addSubview($inner);

    expect($inner->isHiddenOrHasHiddenAncestor())->toBeFalse();

    $outer->setHidden(true);
    expect($inner->isHiddenOrHasHiddenAncestor())->toBeTrue()
        ->and($inner->isHidden())->toBeFalse();
});

it('makes a checkbox that toggles its state', function (): void {
    $box = NSButton::checkboxWithTitleTargetAction('Tick', null, null);
    $box->setState(NSControlStateValue::ON);
    $box->setContentTintColor(NSColor::colorWithRedGreenBlueAlpha(0.0, 0.0, 1.0, 1.0));

    expect($box->state())->toBe(NSControlStateValue::ON)
        ->and(round($box->contentTintColor()->blueComponent(), 2))->toBe(1.0);
});

it('edits a text field and reads its control values', function (): void {
    $field = NSTextField::textFieldWithString('a');
    $field->setStringValue('b');
    $field->setPlaceholderString('type here');
    $field->setEditable(false);
    $field->setBezeled(false);
    $field->setDrawsBackground(false);
    $field->setTextColor(NSColor::colorWithRedGreenBlueAlpha(1.0, 0.0, 0.0, 1.0));
    $field->setBackgroundColor(NSColor::colorWithRedGreenBlueAlpha(0.0, 1.0, 0.0, 1.0));
    $field->setAlignment(NSTextAlignment::CENTER);
    $field->setFont(NSFont::systemFontOfSizeWeight(11.0, NSFont::WEIGHT_REGULAR));
    $field->setLineBreakMode(NSLineBreakMode::TRUNCATING_TAIL);
    $field->setMaximumNumberOfLines(2);
    $field->setPreferredMaxLayoutWidth(120.0);
    $field->setDelegate($delegate = new ObjCDelegate('NSTextFieldDelegate'));
    $field->sizeToFit();

    expect($field->stringValue())->toBe('b')
        ->and($field->placeholderString())->toBe('type here')
        ->and($field->isEditable())->toBeFalse()
        ->and($field->isBezeled())->toBeFalse()
        ->and($field->drawsBackground())->toBeFalse()
        ->and(round($field->textColor()->redComponent(), 2))->toBe(1.0)
        ->and(round($field->backgroundColor()->greenComponent(), 2))->toBe(1.0)
        ->and($field->alignment())->toBe(NSTextAlignment::CENTER)
        ->and($field->font()->pointSize())->toBe(11.0)
        ->and($field->lineBreakMode())->toBe(NSLineBreakMode::TRUNCATING_TAIL)
        ->and($field->maximumNumberOfLines())->toBe(2)
        ->and($field->preferredMaxLayoutWidth())->toBe(120.0)
        ->and($field->delegate())->toBe($delegate)
        ->and($field->frame()->width)->toBeGreaterThan(0.0);

    $label = NSTextField::labelWithString('read me');
    expect($label->stringValue())->toBe('read me')
        ->and($label->isEditable())->toBeFalse();
});

it('holds a secret in a secure text field', function (): void {
    $secret = NSSecureTextField::initWithFrame(new NSRect(0, 0, 100, 22));
    $secret->setStringValue('hunter2');

    expect($secret)->toBeInstanceOf(NSTextField::class)
        ->and($secret->stringValue())->toBe('hunter2');
});

it('flips a switch', function (): void {
    $switch = NSSwitch::initWithFrame(new NSRect(0, 0, 40, 20));
    $switch->setState(NSControlStateValue::ON);

    expect($switch->state())->toBe(NSControlStateValue::ON);
});

it('tracks a slider\'s cell one step at a time, without sending the action', function (): void {
    $fired = 0;
    $target = new ObjCTarget(function () use (&$fired): void {
        $fired++;
    });
    $slider = NSSlider::sliderWithValueMinValueMaxValueTargetAction(100.0, 100.0, 300.0, $target, ObjCTarget::ACTION);
    $slider->setContinuous(true);
    $slider->setFrame(new NSRect(0, 0, 200, 24));
    $cell = $slider->cell();

    $started = $cell->startTrackingAtInView(new NSPoint(12.0, 12.0), $slider);
    $continues = $cell->continueTrackingAtInView(new NSPoint(12.0, 12.0), new NSPoint(100.0, 12.0), $slider);
    $midway = $slider->doubleValue();
    $cell->continueTrackingAtInView(new NSPoint(100.0, 12.0), new NSPoint(400.0, 12.0), $slider);
    $cell->stopTrackingAtInViewMouseIsUp(new NSPoint(400.0, 12.0), new NSPoint(400.0, 12.0), $slider, true);

    expect($cell)->toBeInstanceOf(NSCell::class)
        ->and($started)->toBeTrue()
        ->and($continues)->toBeTrue()
        ->and($midway)->toBeGreaterThan(150.0)->toBeLessThan(250.0)
        ->and($slider->doubleValue())->toBe(300.0)
        ->and($fired)->toBe(0);
});

it('slides a value between its bounds', function (): void {
    $target = new ObjCTarget(fn () => null);
    $slider = NSSlider::sliderWithValueMinValueMaxValueTargetAction(5.0, 0.0, 10.0, $target, ObjCTarget::ACTION);
    $slider->setDoubleValue(7.5);
    $slider->setMinValue(1.0);
    $slider->setMaxValue(9.0);
    $slider->setContinuous(true);
    $slider->setIntegerValue(3);

    expect($slider->doubleValue())->toBe(3.0)
        ->and($slider->integerValue())->toBe(3)
        ->and($slider->minValue())->toBe(1.0)
        ->and($slider->maxValue())->toBe(9.0)
        ->and($slider->isContinuous())->toBeTrue();
});

it('lists and selects pop-up items', function (): void {
    $popup = NSPopUpButton::initWithFramePullsDown(new NSRect(0, 0, 100, 22), false);
    $popup->addItemWithTitle('a');
    $popup->addItemsWithTitles(['b', 'c']);
    $popup->selectItemAtIndex(1);

    expect($popup->numberOfItems())->toBe(3)
        ->and($popup->indexOfSelectedItem())->toBe(1)
        ->and($popup->titleOfSelectedItem())->toBe('b')
        ->and($popup->itemTitles())->toBe(['a', 'b', 'c']);

    $popup->removeAllItems();
    expect($popup->numberOfItems())->toBe(0)
        ->and($popup->titleOfSelectedItem())->toBeNull();
});

it('picks a date', function (): void {
    $picker = NSDatePicker::initWithFrame(new NSRect(0, 0, 200, 22));
    $picker->setDatePickerStyle(NSDatePickerStyle::TEXT_FIELD);
    $picker->setDatePickerElements(NSDatePicker::ELEMENT_YEAR_MONTH_DAY);
    $picker->setDatePickerMode(NSDatePickerMode::SINGLE);
    $picker->setDateValue(NSDate::dateWithTimeIntervalSince1970(86400.0));

    expect($picker->dateValue()->timeIntervalSince1970())->toBe(86400.0)
        ->and([NSDatePicker::ELEMENT_HOUR_MINUTE, NSDatePicker::ELEMENT_HOUR_MINUTE_SECOND, NSDatePicker::ELEMENT_TIME_ZONE, NSDatePicker::ELEMENT_YEAR_MONTH, NSDatePicker::ELEMENT_YEAR_MONTH_DAY, NSDatePicker::ELEMENT_ERA])
        ->toBe([0x000c, 0x000e, 0x0010, 0x00c0, 0x00e0, 0x0100]);
});

it('animates a progress indicator', function (): void {
    $bar = NSProgressIndicator::initWithFrame(new NSRect(0, 0, 100, 20));
    $bar->setStyle(NSProgressIndicatorStyle::BAR);
    $bar->setMinValue(0.0);
    $bar->setMaxValue(50.0);
    $bar->setDoubleValue(25.0);
    $bar->setIndeterminate(true);
    $bar->setDisplayedWhenStopped(false);
    $bar->startAnimation(null);
    $bar->stopAnimation(null);

    expect($bar->minValue())->toBe(0.0)
        ->and($bar->maxValue())->toBe(50.0)
        ->and($bar->doubleValue())->toBe(25.0)
        ->and($bar->isIndeterminate())->toBeTrue();

    $bar->setIndeterminate(false);
    expect($bar->isIndeterminate())->toBeFalse();
});

it('loads an image from disk into an image view', function (): void {
    $path = sys_get_temp_dir().'/appkit-one-pixel.png';
    file_put_contents($path, base64_decode('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg=='));
    $image = NSImage::initWithContentsOfFile($path);
    $view = NSImageView::imageViewWithImage($image);
    $view->setImageScaling(NSImageScaling::PROPORTIONALLY_UP_OR_DOWN);
    $empty = NSImageView::initWithFrame(new NSRect(0, 0, 10, 10));
    $empty->setImage($image);
    $empty->setImage(null);

    expect($image->size()->width)->toBe(1.0)
        ->and($view->image())->toBe($image)
        ->and($view->imageScaling())->toBe(NSImageScaling::PROPORTIONALLY_UP_OR_DOWN)
        ->and($empty->image())->toBeNull()
        ->and(NSImage::initWithContentsOfFile('/nope.png'))->toBeNull();
    unlink($path);
});

it('draws an image at the size set on it, and a button fits that size', function (): void {
    $path = sys_get_temp_dir().'/appkit-one-pixel.png';
    file_put_contents($path, base64_decode('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNkYPhfDwAChwGA60e6kgAAAABJRU5ErkJggg=='));
    $image = NSImage::initWithContentsOfFile($path);
    $image->setSize(new NSSize(16.0, 12.0));
    $button = NSButton::buttonWithTitleTargetAction('', null, null);
    $button->setBordered(false);
    $button->setImage($image);
    $button->setImagePosition(NSCellImagePosition::IMAGE_ONLY);

    expect([$image->size()->width, $image->size()->height])->toBe([16.0, 12.0])
        ->and([$button->fittingSize()->width, $button->fittingSize()->height])->toBe([16.0, 12.0]);
    unlink($path);
});

it('draws a box as a separator', function (): void {
    $box = NSBox::initWithFrame(new NSRect(0, 0, 100, 1));
    $box->setBoxType(NSBoxType::SEPARATOR);

    expect($box->boxType())->toBe(NSBoxType::SEPARATOR);
});

it('scrolls a text view', function (): void {
    $scroll = NSTextView::scrollableTextView();
    $text = $scroll->documentView();
    $text->setString('hello');
    $text->setEditable(false);
    $text->setFont(NSFont::systemFontOfSizeWeight(14.0, NSFont::WEIGHT_MEDIUM));
    $text->setTextColor(NSColor::colorWithRedGreenBlueAlpha(0.0, 0.0, 1.0, 1.0));
    $text->setDelegate($delegate = new ObjCDelegate('NSTextViewDelegate'));
    $scroll->setHasVerticalScroller(true);
    $scroll->setHasHorizontalScroller(false);
    $scroll->setDrawsBackground(false);

    expect($text)->toBeInstanceOf(NSTextView::class)
        ->and($text->string())->toBe('hello')
        ->and($text->isEditable())->toBeFalse()
        ->and($text->font()->pointSize())->toBe(14.0)
        ->and(round($text->textColor()->blueComponent(), 2))->toBe(1.0)
        ->and($text->delegate())->toBe($delegate)
        ->and($scroll->hasVerticalScroller())->toBeTrue()
        ->and($scroll->hasHorizontalScroller())->toBeFalse()
        ->and($scroll->drawsBackground())->toBeFalse()
        ->and($scroll->contentSize()->width)->toBeGreaterThanOrEqual(0.0);

    $other = NSScrollView::initWithFrame(new NSRect(0, 0, 50, 50));
    $other->setDocumentView(NSTextView::initWithFrame(new NSRect(0, 0, 50, 50)));
    expect($other->documentView())->toBeInstanceOf(NSTextView::class);
});

it('sets a paragraph style tab interval with no explicit stops', function (): void {
    $style = NSMutableParagraphStyle::init();
    $style->setDefaultTabInterval(28.0);
    $style->setTabStops([]);

    expect($style->defaultTabInterval())->toBe(28.0)
        ->and($style->tabStops())->toBe([]);
});

it('gives a text view a default paragraph style and an alignment', function (): void {
    $text = NSTextView::initWithFrame(new NSRect(0, 0, 50, 50));
    $style = NSMutableParagraphStyle::init();
    $style->setDefaultTabInterval(28.0);
    $text->setDefaultParagraphStyle($style);
    $text->setAlignment(NSTextAlignment::RIGHT);

    expect($text->defaultParagraphStyle()->defaultTabInterval())->toBe(28.0)
        ->and($text->alignment())->toBe(NSTextAlignment::RIGHT);
});

it('sends a control action to a target', function (): void {
    $hits = 0;
    $target = new ObjCTarget(function () use (&$hits): void {
        $hits++;
    });
    $slider = NSSlider::sliderWithValueMinValueMaxValueTargetAction(1.0, 0.0, 2.0, $target, ObjCTarget::ACTION);

    expect($slider->sendActionTo(ObjCTarget::ACTION, $target))->toBeTrue()
        ->and($slider->sendActionTo($slider->action(), $slider->target()))->toBeTrue()
        ->and($hits)->toBe(2)
        ->and($slider->sendActionTo(null, $target))->toBeFalse();
});

it('keeps duplicate titles when items go through the pop-up menu', function (): void {
    $popup = NSPopUpButton::initWithFramePullsDown(new NSRect(0, 0, 100, 22), false);
    foreach (['a', 'a', 'b'] as $title) {
        $popup->menu()->addItem(NSMenuItem::initWithTitleActionKeyEquivalent($title, null, ''));
    }
    $popup->selectItemAtIndex(1);

    expect($popup->numberOfItems())->toBe(3)
        ->and($popup->itemTitles())->toBe(['a', 'a', 'b'])
        ->and($popup->indexOfSelectedItem())->toBe(1);
});

it('shows a date picker in a named time zone', function (): void {
    $zone = NSTimeZone::timeZoneWithName('Pacific/Auckland');
    $picker = NSDatePicker::initWithFrame(new NSRect(0, 0, 200, 22));
    $picker->setTimeZone($zone);

    expect($zone->name())->toBe('Pacific/Auckland')
        ->and($picker->timeZone()->name())->toBe('Pacific/Auckland')
        ->and(NSTimeZone::timeZoneWithName('Nowhere/Nothing'))->toBeNull();
});

it('paints a text view and a table view background', function (): void {
    $text = NSTextView::initWithFrame(new NSRect(0, 0, 50, 50));
    $table = NSTableView::initWithFrame(new NSRect(0, 0, 50, 50));
    $red = NSColor::colorWithRedGreenBlueAlpha(1.0, 0.0, 0.0, 1.0);
    $text->setBackgroundColor($red);
    $text->setDrawsBackground(false);
    $table->setBackgroundColor($red);

    expect(round($text->backgroundColor()->redComponent(), 2))->toBe(1.0)
        ->and($text->drawsBackground())->toBeFalse()
        ->and(round($table->backgroundColor()->redComponent(), 2))->toBe(1.0);
});

it('measures laid-out text through the layout manager', function (): void {
    $text = NSTextView::initWithFrame(new NSRect(0, 0, 200, 10));
    $text->setString("one\ntwo\nthree");
    $manager = $text->layoutManager();
    $container = $text->textContainer();
    $manager->ensureLayoutForTextContainer($container);

    expect($manager)->toBeInstanceOf(NSLayoutManager::class)
        ->and($container)->toBeInstanceOf(NSTextContainer::class)
        ->and($manager->usedRectForTextContainer($container)->height)->toBeGreaterThan(30.0)
        ->and($text->textContainerInset()->height)->toBeGreaterThanOrEqual(0.0);
});

it('carries a link and a font in an attributed string that a selectable label shows', function (): void {
    $url = NSURL::URLWithString('https://example.com/docs');
    $font = NSFont::systemFontOfSizeWeight(15.0, NSFont::WEIGHT_REGULAR);
    $text = NSAttributedString::initWithStringAttributes('the docs', [NSLinkAttributeName => $url, NSFontAttributeName => $font]);
    $label = NSTextField::labelWithAttributedString($text);
    $before = [$label->isSelectable(), $label->allowsEditingTextAttributes()];
    $label->setSelectable(true);
    $label->setAllowsEditingTextAttributes(true);
    $label->setAttributedStringValue(NSAttributedString::initWithStringAttributes('docs', [NSLinkAttributeName => 'https://example.com/a b']));
    $shown = $label->attributedStringValue();

    expect([NSLinkAttributeName, NSFontAttributeName])->toBe(['NSLink', 'NSFont'])
        ->and($url->absoluteString())->toBe('https://example.com/docs')
        ->and([$text->string(), $text->length()])->toBe(['the docs', 8])
        ->and($text->attributeAtIndexEffectiveRange(NSLinkAttributeName, 0)[0]->absoluteString())->toBe('https://example.com/docs')
        ->and($text->attributeAtIndexEffectiveRange(NSFontAttributeName, 7)[0]->pointSize())->toBe(15.0)
        ->and($text->attributeAtIndexEffectiveRange('NSVenusianAbsent', 0)[0])->toBeNull()
        ->and(method_exists($text, 'attributeAtIndex'))->toBeFalse()
        ->and($before)->toBe([false, false])
        ->and([$label->isSelectable(), $label->allowsEditingTextAttributes(), $label->isEditable()])->toBe([true, true, false])
        ->and($shown->string())->toBe('docs')
        ->and($shown->attributeAtIndexEffectiveRange(NSLinkAttributeName, 0)[0])->toBe('https://example.com/a b')
        ->and(fn () => $text->attributeAtIndexEffectiveRange(NSLinkAttributeName, 99))->toThrow(AppKitException::class)
        ->and(fn () => NSAttributedString::initWithStringAttributes('x', ['NSLink' => []]))->toThrow(TypeError::class);
});

it('aligns attributed text through a paragraph style', function (): void {
    $style = NSMutableParagraphStyle::init();
    $natural = $style->alignment();
    $style->setAlignment(NSTextAlignment::CENTER);
    $label = NSTextField::labelWithAttributedString(NSAttributedString::initWithStringAttributes('docs', [NSParagraphStyleAttributeName => $style]));
    $label->setSelectable(true);
    $label->setAllowsEditingTextAttributes(true);
    $shown = $label->attributedStringValue()->attributeAtIndexEffectiveRange(NSParagraphStyleAttributeName, 0)[0];

    expect(NSParagraphStyleAttributeName)->toBe('NSParagraphStyle')
        ->and($natural)->toBe(NSTextAlignment::NATURAL)
        ->and($style)->toBeInstanceOf(NSParagraphStyle::class)
        ->and($style->alignment())->toBe(NSTextAlignment::CENTER)
        ->and($shown)->toBeInstanceOf(NSParagraphStyle::class)
        ->and($shown->alignment())->toBe(NSTextAlignment::CENTER);
});

it('has the shared workspace, which opens URLs', function (): void {
    expect(NSWorkspace::sharedWorkspace())->toBeInstanceOf(NSWorkspace::class)
        ->and(NSWorkspace::sharedWorkspace())->toBe(NSWorkspace::sharedWorkspace())
        ->and(method_exists(NSWorkspace::class, 'openURL'))->toBeTrue();
});

it('styles a text view\'s storage with colour attributes and text blocks and reads them back', function (): void {
    $text = NSTextView::scrollableTextView()->documentView();
    $text->setString("one\ntwo\nthree");
    $storage = $text->textStorage();
    $red = NSColor::colorWithRedGreenBlueAlpha(1.0, 0.0, 0.0, 1.0);
    $block = NSTextBlock::init();
    $block->setBackgroundColor($red);
    $block->setValueTypeForDimension(100.0, NSTextBlockValueType::PERCENTAGE_VALUE_TYPE, NSTextBlockDimension::WIDTH);
    $style = NSMutableParagraphStyle::init();
    $style->setTextBlocks([$block]);

    $storage->beginEditing();
    $storage->addAttributeValueRange(NSForegroundColorAttributeName, $red, new NSRange(4, 3));
    $storage->addAttributeValueRange(NSBackgroundColorAttributeName, $red, new NSRange(0, 1));
    $storage->addAttributeValueRange(NSParagraphStyleAttributeName, $style, new NSRange(8, 5));
    $storage->endEditing();
    $blocks = $storage->attributeAtIndexEffectiveRange(NSParagraphStyleAttributeName, 8)[0]->textBlocks();

    expect($storage)->toBeInstanceOf(NSTextStorage::class)
        ->and($storage)->toBeInstanceOf(NSMutableAttributedString::class)
        ->and([NSForegroundColorAttributeName, NSBackgroundColorAttributeName])->toBe(['NSColor', 'NSBackgroundColor'])
        ->and(round($storage->attributeAtIndexEffectiveRange(NSForegroundColorAttributeName, 5)[0]->redComponent(), 2))->toBe(1.0)
        ->and($storage->attributeAtIndexEffectiveRange(NSBackgroundColorAttributeName, 1)[0])->toBeNull()
        ->and($blocks)->toHaveCount(1)
        ->and(round($blocks[0]->backgroundColor()->redComponent(), 2))->toBe(1.0)
        ->and($blocks[0]->valueForDimension(NSTextBlockDimension::WIDTH))->toBe(100.0)
        ->and($blocks[0]->valueTypeForDimension(NSTextBlockDimension::WIDTH))->toBe(NSTextBlockValueType::PERCENTAGE_VALUE_TYPE)
        ->and(NSTextBlockValueType::ABSOLUTE_VALUE_TYPE->value)->toBe(0);

    $storage->removeAttributeRange(NSBackgroundColorAttributeName, new NSRange(0, $storage->length()));
    $storage->setAttributedString(NSAttributedString::initWithStringAttributes('plain', []));
    expect($storage->attributeAtIndexEffectiveRange(NSBackgroundColorAttributeName, 0)[0])->toBeNull()
        ->and($storage->attributeAtIndexEffectiveRange(NSParagraphStyleAttributeName, 0)[0])->toBeNull()
        ->and($text->string())->toBe('plain')
        ->and(fn () => $storage->addAttributeValueRange(NSForegroundColorAttributeName, $red, new NSRange(3, 9)))->toThrow(AppKitException::class, 'NSRangeException')
        ->and(fn () => $style->setTextBlocks(['x']))->toThrow(TypeError::class, 'NSTextBlock');
});

it('selects in a text view, finds a glyph\'s rect and scrolls its clip view', function (): void {
    $scroll = NSTextView::scrollableTextView();
    $scroll->setFrame(new NSRect(0, 0, 200, 100));
    $text = $scroll->documentView();
    $text->setString(implode("\n", array_map(fn (int $i): string => "line {$i}", range(1, 200))));
    $text->setSelectedRange(new NSRange(5, 3));
    $manager = $text->layoutManager();
    $container = $text->textContainer();
    $manager->ensureLayoutForTextContainer($container);
    [$glyphs, $actual] = $manager->glyphRangeForCharacterRangeActualCharacterRange(new NSRange(700, 1));
    $rect = $manager->boundingRectForGlyphRangeInTextContainer($glyphs, $container);
    $clip = $scroll->contentView();
    $clip->setPostsBoundsChangedNotifications(true);
    $moved = 0;
    $token = NSNotificationCenter::defaultCenter()->addObserverForNameObjectQueueUsingBlock(NSViewBoundsDidChangeNotification, $clip, null, function () use (&$moved): void { $moved++; });
    $clip->scrollToPoint(new NSPoint(0.0, 300.0));
    $scroll->reflectScrolledClipView($clip);
    NSNotificationCenter::defaultCenter()->removeObserver($token);

    expect([$text->selectedRange()->location, $text->selectedRange()->length])->toBe([5, 3])
        ->and($glyphs)->toBeInstanceOf(NSRange::class)
        ->and([$actual->location, $actual->length])->toBe([700, 1])
        ->and(fn () => new NSRange(1))->toThrow(ArgumentCountError::class)
        ->and((new ReflectionProperty(NSRange::class, 'location'))->hasDefaultValue())->toBeFalse()
        ->and($rect->y)->toBeGreaterThan(100.0)
        ->and($clip)->toBeInstanceOf(NSClipView::class)
        ->and($clip->postsBoundsChangedNotifications())->toBeTrue()
        ->and($clip->bounds()->y)->toBeGreaterThan(0.0)
        ->and($scroll->documentVisibleRect()->y)->toBe($clip->bounds()->y)
        ->and($moved)->toBeGreaterThan(0)
        ->and(NSViewBoundsDidChangeNotification)->toBe('NSViewBoundsDidChangeNotification');

    // AppKit clamps a selection past the end to the end of the text.
    $length = strlen($text->string());
    $text->setSelectedRange(new NSRange(5000, 1));
    expect([$text->selectedRange()->location, $text->selectedRange()->length])->toBe([$length, 0]);
    $text->scrollRangeToVisible(new NSRange(0, 1));
});

it('turns a text view\'s wrapping off through its container and resizing, and makes the monospaced system font', function (): void {
    $text = NSTextView::scrollableTextView()->documentView();
    $container = $text->textContainer();
    $container->setWidthTracksTextView(false);
    $container->setSize(new NSSize(1.0e7, 1.0e7));
    $text->setHorizontallyResizable(true);
    $text->setMaxSize(new NSSize(1.0e7, 1.0e7));
    $font = NSFont::monospacedSystemFontOfSizeWeight(12.0, NSFont::WEIGHT_REGULAR);
    $text->layoutManager()->setAllowsNonContiguousLayout(true);

    expect($container->widthTracksTextView())->toBeFalse()
        ->and($text->layoutManager()->allowsNonContiguousLayout())->toBeTrue()
        ->and($container->size()->width)->toBe(1.0e7)
        ->and($text->isHorizontallyResizable())->toBeTrue()
        ->and($text->maxSize()->height)->toBe(1.0e7)
        ->and($font->pointSize())->toBe(12.0)
        ->and($font->familyName())->not->toBeNull();
});

it('reads an attribute with the run it covers', function (): void {
    $storage = NSTextView::scrollableTextView()->documentView()->textStorage();
    $storage->setAttributedString(NSAttributedString::initWithStringAttributes('one two three', []));
    $blue = NSColor::colorWithRedGreenBlueAlpha(0.0, 0.0, 1.0, 1.0);
    $storage->addAttributeValueRange('VenusianMark', $blue, new NSRange(4, 3));

    [$value, $run] = $storage->attributeAtIndexEffectiveRange('VenusianMark', 5);
    [$before, $gap] = $storage->attributeAtIndexEffectiveRange('VenusianMark', 0);

    expect(round($value->blueComponent(), 2))->toBe(1.0)
        ->and([$run->location, $run->length])->toBe([4, 3])
        ->and($before)->toBeNull()
        ->and([$gap->location, $gap->length])->toBe([0, 4])
        ->and(fn () => $storage->attributeAtIndexEffectiveRange('VenusianMark', 13))->toThrow(AppKitException::class, 'NSRangeException')
        // -1 reaches AppKit as NSUIntegerMax, past the end.
        ->and(fn () => $storage->attributeAtIndexEffectiveRange('VenusianMark', -1))->toThrow(AppKitException::class, 'NSRangeException');
});

it('refuses a colour attribute value of another class, and passes the other attributes through', function (): void {
    $storage = NSTextView::scrollableTextView()->documentView()->textStorage();
    $storage->setAttributedString(NSAttributedString::initWithStringAttributes('styled', []));
    $red = NSColor::colorWithRedGreenBlueAlpha(1.0, 0.0, 0.0, 1.0);
    $font = NSFont::systemFontOfSizeWeight(12.0, NSFont::WEIGHT_REGULAR);
    $storage->addAttributeValueRange('VenusianAnything', $font, new NSRange(0, 1));
    $plain = NSAttributedString::initWithStringAttributes('x', ['VenusianAnything' => $red]);

    expect(fn () => $storage->addAttributeValueRange(NSForegroundColorAttributeName, $font, new NSRange(0, 1)))
        ->toThrow(TypeError::class, 'value for NSForegroundColorAttributeName must be an NSColor, NSFont given')
        ->and(NSAttributedString::initWithStringAttributes('x', [NSParagraphStyleAttributeName => $red])->attributeAtIndexEffectiveRange(NSParagraphStyleAttributeName, 0)[0])
        ->toBe($red)
        ->and(NSAttributedString::initWithStringAttributes('x', [NSFontAttributeName => $red])->attributeAtIndexEffectiveRange(NSFontAttributeName, 0)[0])
        ->toBe($red)
        ->and(NSAttributedString::initWithStringAttributes('x', [NSLinkAttributeName => $red])->attributeAtIndexEffectiveRange(NSLinkAttributeName, 0)[0])
        ->toBe($red)
        ->and(fn () => NSAttributedString::initWithStringAttributes('x', [NSForegroundColorAttributeName => 'red']))
        ->toThrow(TypeError::class, 'must be an NSColor, string given')
        ->and(fn () => NSAttributedString::initWithStringAttributes('x', [NSBackgroundColorAttributeName => 'red']))
        ->toThrow(TypeError::class, 'value for NSBackgroundColorAttributeName must be an NSColor, string given')
        ->and($storage->attributeAtIndexEffectiveRange('VenusianAnything', 0)[0]->pointSize())->toBe(12.0)
        ->and(round($plain->attributeAtIndexEffectiveRange('VenusianAnything', 0)[0]->redComponent(), 2))->toBe(1.0);
});

function controlsImage(int $pixels, float $points): NSImage
{
    $provider = CGDataProvider::createWithCFData(CFData::create(null, str_repeat("\x20\x40\xff\xff", $pixels * $pixels), $pixels * $pixels * 4));
    $cg = CGImage::create($pixels, $pixels, 8, 32, $pixels * 4, CGColorSpace::createWithName(kCGColorSpaceSRGB), kCGImageAlphaLast | kCGBitmapByteOrder32Big, $provider, null, false, kCGRenderingIntentDefault);

    return NSImage::initWithCGImageSize($cg, new NSSize($points, $points));
}

it('gives a button an image, an image position and no bezel', function (): void {
    $button = NSButton::buttonWithTitleTargetAction('Open', null, null);
    $image = controlsImage(32, 16.0);

    $button->setImage($image);
    $button->setImagePosition(NSCellImagePosition::IMAGE_ABOVE);
    $button->setBordered(false);

    expect($button->image())->toBe($image)
        ->and($button->image()->size()->width)->toBe(16.0)
        ->and($button->imagePosition())->toBe(NSCellImagePosition::IMAGE_ABOVE)
        ->and($button->isBordered())->toBeFalse();

    $button->setImage(null);
    expect($button->image())->toBeNull();
});

it('round-trips a button\'s bezel style; the help bezel sizes the button as a square', function (): void {
    $button = NSButton::buttonWithTitleTargetAction('', null, null);
    $initial = $button->bezelStyle();
    $plain = $button->intrinsicContentSize();

    $button->setBezelStyle(NSBezelStyle::HELP_BUTTON);
    $help = $button->intrinsicContentSize();

    expect($button->bezelStyle())->toBe(NSBezelStyle::HELP_BUTTON)
        ->and($help->width)->toBeGreaterThan(0.0)
        ->and($help->width)->toBe($help->height)
        ->and([$help->width, $help->height])->not->toBe([$plain->width, $plain->height]);

    $button->setBezelStyle($initial);
    expect($button->bezelStyle())->toBe($initial);
});

it('round-trips a button\'s image-hugs-title flag', function (): void {
    $button = NSButton::buttonWithTitleTargetAction('Open', null, null);
    $initial = $button->imageHugsTitle();

    $button->setImageHugsTitle(! $initial);
    expect($button->imageHugsTitle())->toBe(! $initial);

    $button->setImageHugsTitle($initial);
    expect($button->imageHugsTitle())->toBe($initial);
});

/** The rightmost x (pixels) of blue image pixels in a BMP screenshot of the window, and the bitmap's width. */
function controlsBlueRightEdge(NSWindow $window): ?array
{
    $file = sys_get_temp_dir().'/hug-'.bin2hex(random_bytes(12)).'.bmp';
    exec('screencapture -x -o -t bmp -l'.$window->windowNumber().' '.escapeshellarg($file).' 2>/dev/null');
    if (! is_file($file)) {
        return null;
    }
    $bmp = file_get_contents($file);
    unlink($file);
    if ($bmp === false || strlen($bmp) < 54) {
        return null;
    }
    $header = unpack('Voffset/x4/Vwidth/lheight/x2/vbpp', substr($bmp, 10, 22));
    $bytes = intdiv($header['bpp'], 8);
    $stride = (int) (ceil($header['width'] * $bytes / 4) * 4);
    $right = -1;
    for ($row = 0; $row < abs($header['height']); $row++) {
        $line = substr($bmp, $header['offset'] + $row * $stride, $header['width'] * $bytes);
        for ($x = $header['width'] - 1; $x > $right; $x--) {
            [$b, $g, $r] = [ord($line[$x * $bytes]), ord($line[$x * $bytes + 1]), ord($line[$x * $bytes + 2])];
            if ($b > 180 && $r < 100 && $b - $r > 100) {
                $right = $x;
                break;
            }
        }
    }

    return [$right, $header['width']];
}

it('groups a trailing image with the title when the button is wider than its content', function (): void {
    $app = NSApplication::sharedApplication();
    $window = newWindow(400, 60);
    $button = NSButton::buttonWithTitleTargetAction('Open', null, null);
    $button->setBordered(false);
    $button->setImage(controlsImage(32, 16.0));
    $button->setImagePosition(NSCellImagePosition::IMAGE_TRAILING);
    $window->setContentView($button);
    $window->makeKeyAndOrderFront(null);
    $button->setImageHugsTitle(false);
    pumpUntil($app, fn () => false, 0.6);
    $off = controlsBlueRightEdge($window);
    $button->setImageHugsTitle(true);
    $button->setNeedsDisplay(true);
    pumpUntil($app, fn () => false, 0.6);
    $on = controlsBlueRightEdge($window);
    $window->close();

    if ($off === null || $on === null || $off[0] < 0) {
        $this->markTestSkipped('no window screenshot available');
    }
    // Off: the image is at the trailing edge. On: it sits beside the centred title, far from it.
    expect($off[0])->toBeGreaterThan($off[1] - 6)
        ->and($on[0])->toBeLessThan($on[1] / 2 + 80)
        ->and($on[0])->toBeGreaterThan(0);
});

it('draws a pull-down flat: a pop-up button is a button', function (): void {
    $pull = NSPopUpButton::initWithFramePullsDown(new NSRect(0.0, 0.0, 150.0, 30.0), true);
    $pull->setBordered(false);

    expect($pull)->toBeInstanceOf(NSButton::class)
        ->and($pull->isBordered())->toBeFalse();
});

it('keeps a control from taking first responder', function (): void {
    $table = NSTableView::initWithFrame(new NSRect(0.0, 0.0, 100.0, 100.0));
    $table->setRefusesFirstResponder(true);

    expect($table->refusesFirstResponder())->toBeTrue();
});

it('moves a child window with its parent until it is removed', function (): void {
    $parent = newWindow(300, 200);
    $child = NSWindow::initWithContentRectStyleMaskBackingDefer(new NSRect(100.0, 100.0, 120.0, 60.0), NSWindowStyleMask::BORDERLESS->value, NSBackingStoreType::BUFFERED, false);
    $child->setReleasedWhenClosed(false);
    $parent->setFrameOrigin(new NSPoint(200.0, 300.0));
    $child->setFrameOrigin(new NSPoint(220.0, 280.0));
    $parent->makeKeyAndOrderFront(null);

    $parent->addChildWindowOrdered($child, NSWindowOrderingMode::ABOVE);
    $parent->setFrameOrigin(new NSPoint(250.0, 320.0));
    expect($child->frame()->x)->toBe(270.0)
        ->and($child->frame()->y)->toBe(300.0);

    $parent->removeChildWindow($child);
    $parent->setFrameOrigin(new NSPoint(200.0, 300.0));
    expect($child->frame()->x)->toBe(270.0);

    $child->close();
    $parent->close();
});

it('converts a view rect to the window and the window rect to the screen', function (): void {
    $window = newWindow(300, 200);
    $window->setFrameOrigin(new NSPoint(200.0, 300.0));
    $view = NSView::initWithFrame(new NSRect(20.0, 30.0, 50.0, 40.0));
    $window->contentView()->addSubview($view);

    $inWindow = $view->convertRectToView($view->bounds(), null);
    $onScreen = $window->convertRectToScreen($inWindow);

    expect($inWindow->x)->toBe(20.0)
        ->and($inWindow->y)->toBe(30.0)
        ->and($onScreen->x)->toBe(220.0)
        ->and($onScreen->y)->toBe(330.0);
    $window->close();
});

it('draws a text field border and reads it back', function (): void {
    $field = NSTextField::textFieldWithString('x');

    $field->setBordered(true);
    expect($field->isBordered())->toBeTrue();

    $field->setBordered(false);
    expect($field->isBordered())->toBeFalse();
});

it('makes a search field, a text field of its own class', function (): void {
    $search = NSSearchField::initWithFrame(new NSRect(0, 0, 160, 22));
    $search->setStringValue('find me');

    expect($search)->toBeInstanceOf(NSSearchField::class)
        ->and($search)->toBeInstanceOf(NSTextField::class)
        ->and($search->className())->toBe('NSSearchField')
        ->and($search->stringValue())->toBe('find me');
});

it('reads and sets whether a text field\'s cell sends the action as editing ends', function (): void {
    $cell = NSTextField::textFieldWithString('typed')->cell();

    // AppKit's default for a text field: the action goes when editing ends by any means.
    expect($cell)->toBeInstanceOf(NSCell::class)
        ->and($cell->sendsActionOnEndEditing())->toBeTrue();

    $cell->setSendsActionOnEndEditing(false);
    expect($cell->sendsActionOnEndEditing())->toBeFalse();

    $cell->setSendsActionOnEndEditing(true);
    expect($cell->sendsActionOnEndEditing())->toBeTrue();
});

it('reads and sets a search field\'s own properties', function (): void {
    $search = NSSearchField::initWithFrame(new NSRect(0, 0, 160, 22));

    // AppKit's defaults: the action goes as the text is typed, there is no menu and no autosave.
    expect($search->sendsWholeSearchString())->toBeFalse()
        ->and($search->sendsSearchStringImmediately())->toBeFalse()
        ->and($search->searchMenuTemplate())->toBeNull()
        ->and($search->recentsAutosaveName())->toBeNull()
        ->and($search->recentSearches())->toBe([]);

    $search->setSendsWholeSearchString(true);
    $search->setSendsSearchStringImmediately(true);
    $search->setMaximumRecents(5);
    $search->setRecentSearches(['mars', 'apollo 11']);
    $search->setRecentsAutosaveName('appkit-test-searches');
    $menu = NSMenu::initWithTitle('Kinds');
    $search->setSearchMenuTemplate($menu);

    expect($search->sendsWholeSearchString())->toBeTrue()
        ->and($search->sendsSearchStringImmediately())->toBeTrue()
        ->and($search->maximumRecents())->toBe(5)
        ->and($search->recentSearches())->toBe(['mars', 'apollo 11'])
        ->and($search->recentsAutosaveName())->toBe('appkit-test-searches')
        ->and($search->searchMenuTemplate()?->isEqual($menu))->toBeTrue();

    $search->setSearchMenuTemplate(null);
    $search->setRecentsAutosaveName(null);

    expect($search->searchMenuTemplate())->toBeNull()
        ->and($search->recentsAutosaveName())->toBeNull();
});

it('places a search field\'s text between its search and cancel buttons', function (): void {
    $search = NSSearchField::initWithFrame(new NSRect(0, 0, 160, 22));
    $button = $search->searchButtonBounds();
    $text = $search->searchTextBounds();
    $cancel = $search->cancelButtonBounds();

    // Left to right inside the field: the search button, the text, the cancel button.
    expect($button)->toBeInstanceOf(NSRect::class)
        ->and($button->x)->toBeGreaterThanOrEqual(0.0)
        ->and($button->width)->toBeGreaterThan(0.0)
        ->and($text->x)->toBeGreaterThan($button->x)
        ->and($text->width)->toBeGreaterThan($button->width)
        ->and($cancel->x)->toBeGreaterThan($text->x)
        ->and($cancel->x + $cancel->width)->toBeLessThanOrEqual(160.0);
});

it('gives a button an attributed title and reads it back', function (): void {
    $button = NSButton::buttonWithTitleTargetAction('Plain', null, null);
    $title = NSAttributedString::initWithStringAttributes('Styled', [NSFontAttributeName => NSFont::systemFontOfSizeWeight(15.0, NSFont::WEIGHT_BOLD)]);

    $button->setAttributedTitle($title);

    expect($button->attributedTitle())->toBeInstanceOf(NSAttributedString::class)
        ->and($button->attributedTitle()->string())->toBe('Styled')
        ->and($button->title())->toBe('Styled')
        ->and($button->attributedTitle()->attributeAtIndexEffectiveRange(NSFontAttributeName, 0)[0]->pointSize())->toBe(15.0);
});

it('makes an SF Symbols image by name, and null for a name no symbol has', function (): void {
    $image = NSImage::imageWithSystemSymbolNameAccessibilityDescription('magnifyingglass', 'Search');

    expect($image)->toBeInstanceOf(NSImage::class)
        ->and($image->size()->width)->toBeGreaterThan(0.0)
        ->and(NSImage::imageWithSystemSymbolNameAccessibilityDescription('magnifyingglass', null))->toBeInstanceOf(NSImage::class)
        ->and(NSImage::imageWithSystemSymbolNameAccessibilityDescription('no.such.symbol.anywhere', null))->toBeNull();
});

it('gives a view a tool tip and a focus ring type, and reads them back', function (): void {
    $view = NSView::initWithFrame(new NSRect(0, 0, 50, 50));

    expect($view->toolTip())->toBeNull()
        ->and($view->focusRingType())->toBe(NSFocusRingType::DEFAULT);

    $view->setToolTip('Hello');
    $view->setFocusRingType(NSFocusRingType::NONE);
    expect($view->toolTip())->toBe('Hello')
        ->and($view->focusRingType())->toBe(NSFocusRingType::NONE);

    $view->setFocusRingType(NSFocusRingType::EXTERIOR);
    $view->setToolTip(null);
    expect($view->focusRingType())->toBe(NSFocusRingType::EXTERIOR)
        ->and($view->toolTip())->toBeNull();
});

it('clips a view to its bounds, and its layer masks with it', function (): void {
    $view = NSView::initWithFrame(new NSRect(0, 0, 50, 50));
    $view->setWantsLayer(true);

    $view->setClipsToBounds(true);
    expect($view->clipsToBounds())->toBeTrue()
        ->and($view->layer()->masksToBounds())->toBeTrue();

    $view->setClipsToBounds(false);
    expect($view->clipsToBounds())->toBeFalse()
        ->and($view->layer()->masksToBounds())->toBeFalse();
});

it('has the link colour, a catalog colour that converts to sRGB', function (): void {
    $link = NSColor::linkColor();

    expect($link)->toBeInstanceOf(NSColor::class)
        ->and($link->description())->toContain('linkColor')
        ->and($link->colorUsingColorSpace(NSColorSpace::sRGBColorSpace())->alphaComponent())->toBe(1.0);
});

it('has the system\'s catalog colours, each under its own name', function (string $name): void {
    $color = NSColor::{$name}();

    // A catalog colour describes itself by its name.
    expect($color)->toBeInstanceOf(NSColor::class)
        ->and($color->description())->toContain($name);
})->with([
    'labelColor', 'secondaryLabelColor', 'tertiaryLabelColor', 'quaternaryLabelColor', 'quinaryLabelColor',
    'textColor', 'placeholderTextColor', 'selectedTextColor', 'textBackgroundColor', 'selectedTextBackgroundColor',
    'unemphasizedSelectedTextBackgroundColor', 'unemphasizedSelectedTextColor', 'textInsertionPointColor',
    'headerTextColor', 'windowFrameTextColor', 'windowBackgroundColor', 'underPageBackgroundColor',
    'controlBackgroundColor', 'controlColor', 'controlTextColor', 'disabledControlTextColor', 'selectedControlColor',
    'selectedControlTextColor', 'alternateSelectedControlTextColor', 'selectedMenuItemTextColor',
    'selectedContentBackgroundColor', 'unemphasizedSelectedContentBackgroundColor', 'keyboardFocusIndicatorColor',
    'findHighlightColor', 'highlightColor', 'shadowColor',
    'systemFillColor', 'secondarySystemFillColor', 'tertiarySystemFillColor', 'quaternarySystemFillColor', 'quinarySystemFillColor',
    'systemRedColor', 'systemGreenColor', 'systemBlueColor', 'systemOrangeColor', 'systemYellowColor', 'systemBrownColor',
    'systemPinkColor', 'systemPurpleColor', 'systemGrayColor', 'systemTealColor', 'systemIndigoColor', 'systemMintColor', 'systemCyanColor',
]);

it('has the scrubber\'s textured background, a pattern colour with no RGB form', function (): void {
    $texture = NSColor::scrubberTexturedBackgroundColor();

    expect($texture)->toBeInstanceOf(NSColor::class)
        ->and($texture->colorUsingColorSpace(NSColorSpace::sRGBColorSpace()))->toBeNull();
});

it('has the separator and grid colours, the system line colours', function (): void {
    $separator = NSColor::separatorColor();
    $grid = NSColor::gridColor();

    expect($separator)->toBeInstanceOf(NSColor::class)
        ->and($separator->description())->toContain('separatorColor')
        ->and($grid)->toBeInstanceOf(NSColor::class)
        ->and($grid->description())->toContain('gridColor');
});

it('takes the content insets it is given once it stops adjusting them itself', function (): void {
    $scroll = NSScrollView::initWithFrame(new NSRect(0, 0, 100, 100));

    expect($scroll->automaticallyAdjustsContentInsets())->toBeTrue();

    $scroll->setAutomaticallyAdjustsContentInsets(false);
    $scroll->setContentInsets(new NSEdgeInsets(1.0, 2.0, 3.0, 4.0));
    $insets = $scroll->contentInsets();

    expect($scroll->automaticallyAdjustsContentInsets())->toBeFalse()
        ->and($insets)->toBeInstanceOf(NSEdgeInsets::class)
        ->and([$insets->top, $insets->left, $insets->bottom, $insets->right])->toBe([1.0, 2.0, 3.0, 4.0]);
});

it('gives a control its size: a large search field is taller than a regular one', function (): void {
    $field = NSSearchField::initWithFrame(new NSRect(0, 0, 100, 22));

    expect($field->controlSize())->toBe(NSControlSize::REGULAR);
    $regular = $field->intrinsicContentSize()->height;

    $field->setControlSize(NSControlSize::LARGE);

    expect($field->controlSize())->toBe(NSControlSize::LARGE)
        ->and($field->intrinsicContentSize()->height)->toBeGreaterThan($regular);
});
