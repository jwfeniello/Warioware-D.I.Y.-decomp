/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyGraphicsListSelection ov017_021e94ac_usa_recovered_types
#define gGraphicsEditTarget target_021a2c94
#define gMessageBank target_021a2760
#define gGraphicsColorPage target_021a2bb4
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define SelectRadioButton target_02011cc8
#define ResetRadioButtons target_02011d3c
#define WrapValueToRange target_021e98b0
#define __dynamic_cast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowTimedBarText target_0203956c
#define gGraphicsEditColor target_021a2b78
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define CountUtf8Characters target_02001174
#define _s32_div_f target_020b3f68
#define SetEntryAnimation target_02011960
#define RenderColorButtonIcons target_021f20c4
#define LoadStampSheetAndRenderIcons target_021f2358
#define RenderTextStampGlyphs target_021f266c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

/* Items on one page of the stamp and text tools (pageItemGroup). */
#define PAGE_ITEMS 11

extern s16 gGraphicsEditColor;   /* the drawing colour */
extern s32 gTypeInfoCDisplayObject;   /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
extern s32 gMessageBank;
extern u32 gGraphicsColorPage;   /* page of the drawing colour */
extern u32 gGraphicsEditTarget;   /* enum GraphicsEditTarget */
s32 CountUtf8Characters(u8 *);
s32 _s32_div_f(s32, s32);
s32 __dynamic_cast(void *, s32 *, s32 *, s32);
s8 *GetMessageString(s32 *, s32);
void PlaySoundEffect(GraphicsSound *, s32);
void SetSpriteAnimationIndex(unsigned char *, s16);
void SetControlVisibility(GraphicsWidget *, s32);
void SetEntryAnimation(GraphicsWidget *, s32, s32);
void SelectRadioButton(GraphicsButtonGroup *, s16);
void ResetRadioButtons(GraphicsButtonGroup *);
void ShowTimedBarText(GraphicsEditor *, s32, s32);
void WrapValueToRange(s32 *, s32, s32);
void RenderColorButtonIcons(GraphicsEditor *);
void LoadStampSheetAndRenderIcons(GraphicsEditor *);
void RenderTextStampGlyphs(GraphicsEditor *);

/* Shows the page the page buttons just changed. Stamp tool: wraps stampPage
 * to the pages of the stamp sheet, redraws the page, selects the chosen
 * stamp only on its own page and shows pageItemMark there; main button 5
 * (animation 0x61) is active for the last stamp category outside a piece
 * edit. Text tool: wraps textPage to the glyphs of the text option's
 * message (11 a page), redraws, selects the chosen glyph likewise; button 5
 * is inactive. Other tools: wraps optionPage to the colour icon rows,
 * redraws, selects the drawing colour on its page and shows colorMark;
 * button 5 (animation 0x5F) is active on the pattern pages outside a piece
 * edit, and the page's prompt (0xF005D + page on a record slot, 0xF0053 +
 * page otherwise) is shown. Each case plays sound 0x73 + page. The
 * pressed button, if any, gets animation 1. */
void ApplyGraphicsListSelection(GraphicsEditor *editor, void *button) {
    s32 tool;
    s32 item;
    s32 glyph;
    s32 colorPage;
    s32 onPage;
    s32 onItemPage;
    s32 onColorPage;
    s32 recordSlot;
    s32 notRecordSlot;
    s32 margin;
    s32 lastCategory;
    s32 patternPage;
    void *widget;

    tool = editor->toolGroup.selected;
    widget = button;
    switch (tool) {
    case GRAPHICS_TOOL_STAMP:
        ResetRadioButtons(&editor->pageItemGroup);
        WrapValueToRange(&editor->stampPage, 0, ((u32) editor->images2524[1].heightTiles >> 1) - 1);
        LoadStampSheetAndRenderIcons(editor);
        if (editor->stampPage == editor->stampItemPage) {
            item = editor->stampItem;
        } else {
            item = -1;
        }
        SelectRadioButton(&editor->pageItemGroup, item);
        if (editor->stampPage == editor->stampItemPage) {
            onPage = 1;
        } else {
            onPage = 0;
        }
        SetControlVisibility(&editor->pageItemMark, onPage);
        PlaySoundEffect(&editor->soundEffects, editor->stampPage + 0x73);
        lastCategory = 0;
        if (editor->subEdit == 0) {
            recordSlot = 1;
            if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
                recordSlot = 0;
            }
            if (recordSlot == 0) {
                notRecordSlot = 1;
            } else {
                notRecordSlot = 0;
            }
            if (editor->stampCategoryGroup.selected == (4 - notRecordSlot)) {
                lastCategory = 1;
            }
        }
        if (lastCategory != 0) {
            SetSpriteAnimationIndex(editor->buttons[5].image, 0x61);
        }
        GRAPHICS_SET_ACTIVE(&editor->buttons[5], lastCategory);
        break;
    case GRAPHICS_TOOL_TEXT:
        ResetRadioButtons(&editor->pageItemGroup);
        WrapValueToRange(&editor->textPage, 0, _s32_div_f(CountUtf8Characters((u8 *) GetMessageString(&gMessageBank, editor->textOptionGroup.selected + 0xE001D)), PAGE_ITEMS) - 1);
        RenderTextStampGlyphs(editor);
        if (editor->textPage == editor->textItemPage) {
            glyph = editor->textItem;
        } else {
            glyph = -1;
        }
        SelectRadioButton(&editor->pageItemGroup, glyph);
        if (editor->textPage == editor->textItemPage) {
            onItemPage = 1;
        } else {
            onItemPage = 0;
        }
        SetControlVisibility(&editor->pageItemMark, onItemPage);
        PlaySoundEffect(&editor->soundEffects, editor->textPage + 0x73);
        editor->buttons[5].active = 0;
        break;
    default:
        ResetRadioButtons(&editor->colorGroup);
        WrapValueToRange(&editor->optionPage, 0, ((u32) editor->images2524[0].heightTiles >> 1) - 1);
        RenderColorButtonIcons(editor);
        if (editor->optionPage == gGraphicsColorPage) {
            colorPage = gGraphicsEditColor;
        } else {
            colorPage = -1;
        }
        SelectRadioButton(&editor->colorGroup, colorPage);
        if (editor->optionPage == gGraphicsColorPage) {
            onColorPage = 1;
        } else {
            onColorPage = 0;
        }
        SetControlVisibility(&editor->colorMark, onColorPage);
        PlaySoundEffect(&editor->soundEffects, editor->optionPage + 0x73);
        patternPage = 0;
        if (editor->subEdit == 0) {
            recordSlot = 1;
            if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
                recordSlot = 0;
            }
            if (recordSlot != 0) {
                margin = 1;
            } else {
                margin = 2;
            }
            if ((u32) gGraphicsColorPage >= (u32) (((u32) editor->images2524[0].heightTiles >> 1) - margin)) {
                patternPage = 1;
            }
        }
        if (patternPage != 0) {
            SetSpriteAnimationIndex(editor->buttons[5].image, 0x5F);
        }
        GRAPHICS_SET_ACTIVE(&editor->buttons[5], patternPage);
        if (gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART) {
            ShowTimedBarText(editor, (s32) GetMessageString(&gMessageBank, editor->optionPage + 0xF005D), 0);
        } else {
            ShowTimedBarText(editor, (s32) GetMessageString(&gMessageBank, editor->optionPage + 0xF0053), 0);
        }
        break;
    }
    if (widget != NULL) {
        widget = (void *) __dynamic_cast(widget, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    if (widget == NULL) {
        return;
    }
    SetEntryAnimation((GraphicsWidget *) widget, 0, 1);
}
