/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsShapeModeControls ov017_021ef78c_usa_m2c_sweep_sp2p4_byte
#define ShowGraphicsStampModeControls ov017_021ef840_usa_m2c_sweep_sp2p4_byte
#define ShowGraphicsTextModeControls ov017_021ef9c8_usa_m2c_sweep_sp2p4_byte
#define LoadBackgroundBehindObject ov017_021f2a18_usa_m2c_sweep_sp2p4_natural
#define RenderPreviousFrameOnionSkin ov017_021f2aa4_usa_m2c_sweep_sp2p4_natural
#define PositionScrollWidget_021f34d0 ov017_021f34d0_usa_m2c_sweep_sp2p4_natural
#define gGraphicsEditTarget target_021a2c94
#define SetControlVisibility target_0200ea20
#define RefreshGraphicsSelectionView target_021ef75c
#define WritePackedTileRegion target_01ff8bc4
#define GetGraphicsEditTargetData target_021f5ec8
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlOffsetX target_0200f520
#define InitPreviewDescriptor target_02016854
#define SetupSpriteTileOffset target_02016860
#define InitFramePreviewCanvas target_02035d60
#define WrapValueToRange target_021e98b0
#define PlaceColorMark target_021f35e0
#define PlaceStampMark target_021f3650
#define PlaceGlyphMark target_021f36b8
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void InitCanvasSurface(GraphicsSurface *, u32, u32);
void FillCanvas(GraphicsSurface *, s32);
void WritePackedTileRegion(GraphicsSurface *, s32);
void SetSpriteAnimationIndex(void *, s32);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(GraphicsWidget *, s16, s16);
void SetControlOffsetX(GraphicsWidget *, s32);
void InitPreviewDescriptor(GraphicsTileLayer *, GraphicsCanvas *, s32, s32);
void SetupSpriteTileOffset(GraphicsTileLayer *);
void InitFramePreviewCanvas(GraphicsSurface *, s32);
void WrapValueToRange(s32 *, s32, s32);
void RefreshGraphicsSelectionView();
void PlaceColorMark(GraphicsEditor *);
void PlaceStampMark(GraphicsEditor *);
void PlaceGlyphMark(GraphicsEditor *);
extern GraphicsAppState gSaveManagerHigh;
extern u8 target_02204784[]; /* layout table; s16 x, y of buttons[25] at 0x42 */
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditFrame; /* frame being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetObjectArtFrameCount(u8 *, s32, s32); /* frame count of an animation */
s32 GetGraphicsEditTargetData(GraphicsEditor *, s32, s32);

/* Panel of the shape tool (5): hides its tool button, moves the tool cursor,
 * shows the shape options and main button 2, hides buttons 1 and 3; button
 * 24 is active while a 16x16 piece is edited (subEdit, not subEditLarge). */
void ShowGraphicsShapeModeControls(GraphicsEditor *editor) {
    s32 active;

    RefreshGraphicsSelectionView();
    SetControlVisibility(&editor->toolButtons[5], 0);
    PlaceColorMark(editor);
    editor->toolGroup.active = 0;
    editor->shapeGroup.active = 1;
    editor->buttons[1].active = 0;
    editor->buttons[2].active = 1;
    editor->buttons[3].active = 0;
    if ((editor->subEdit != 0) && (editor->subEditLarge == 0)) {
        active = 1;
    } else {
        active = 0;
    }
    GRAPHICS_SET_ACTIVE(&editor->buttons[24], active);
}

/* Panel of the stamp tool (6): hides its tool button, shows the stamp
 * categories and the stamp page, hides the colours. Main button 5 is
 * shown, and active with icon 0x61 only for the last stamp category (4 on
 * a record slot, 3 otherwise) outside a piece edit. Widget 6 of
 * toolPanel is shown for stamps 3 or more tiles wide. */
void ShowGraphicsStampModeControls(GraphicsEditor *editor) {
    s32 visible;
    s32 isRecordSlot;
    s32 notRecordSlot;
    s32 lastCategory;

    RefreshGraphicsSelectionView();
    SetControlVisibility(&editor->toolButtons[GRAPHICS_TOOL_STAMP], 0);
    PlaceStampMark(editor);
    editor->toolGroup.active = 0;
    editor->stampCategoryGroup.active = 1;
    editor->colorGroup.active = 0;
    lastCategory = 0;
    editor->colorMark.active = 0;
    editor->pageItemGroup.active = 1;
    editor->pageItemMark.active = 1;
    editor->buttons[1].active = 0;
    editor->buttons[2].active = 1;
    editor->buttons[3].active = 0;
    if (editor->subEdit == 0) {
        isRecordSlot = 1;
        if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
            isRecordSlot = 0;
        }
        if (isRecordSlot == 0) {
            notRecordSlot = 1;
        } else {
            notRecordSlot = 0;
        }
        if (editor->stampCategoryGroup.selected == (4 - notRecordSlot)) {
            lastCategory = 1;
        }
    }
    SetControlVisibility(&editor->buttons[5], 1);
    if (lastCategory != 0) {
        SetSpriteAnimationIndex(editor->buttons[5].image, 0x61);
    }
    editor->buttons[5].touchDisabled = 0;
    GRAPHICS_SET_ACTIVE(&editor->buttons[5], lastCategory);
    editor->buttons[24].active = 0;
    if ((u32) editor->stampImage.widthTiles >= 3U) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility(&editor->toolPanel[6], visible);
}

/* Panel of the text tool (7): hides its tool button, shows the text
 * options and the glyph page, hides the colours and buttons 1, 3, 5 and
 * 24; buttons 17 and 18 are activated, button 16 unless a record slot
 * (edit target 2) is edited. */
void ShowGraphicsTextModeControls(GraphicsEditor *editor) {
    s32 active;

    RefreshGraphicsSelectionView();
    SetControlVisibility(&editor->toolButtons[GRAPHICS_TOOL_TEXT], 0);
    PlaceGlyphMark(editor);
    editor->toolGroup.active = 0;
    editor->textOptionGroup.active = 1;
    editor->colorGroup.active = 0;
    editor->colorMark.active = 0;
    editor->pageItemGroup.active = 1;
    editor->pageItemMark.active = 1;
    editor->buttons[1].active = 0;
    editor->buttons[2].active = 1;
    editor->buttons[3].active = 0;
    editor->buttons[5].active = 0;
    editor->buttons[24].active = 0;
    if (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) {
        active = 1;
    } else {
        active = 0;
    }
    /* buttons[16].active (0xA654), written through a byte offset:
     * GRAPHICS_SET_ACTIVE on buttons[16] compiles differently here. */
    ((u8 *) editor)[0xA654] = (u8) ((((u8 *) editor)[0xA654] & ~1) | (active & 1));
    editor->buttons[17].active = 1;
    editor->buttons[18].active = 1;
}

/* When an object frame is edited, loads the microgame background (edit
 * target 0) into backgroundCanvas, 24x16 tiles at 8 bits per pixel, and
 * shows it on backgroundLayer, probably behind the object. */
void LoadBackgroundBehindObject(GraphicsEditor *editor) {
    if (gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) {
        return;
    }
    editor->backgroundCanvas.surface.format = CANVAS_8BPP;
    InitCanvasSurface(&editor->backgroundCanvas.surface, 0x18U, 0x10U);
    WritePackedTileRegion(&editor->backgroundCanvas.surface, GetGraphicsEditTargetData(editor, GRAPHICS_EDIT_BACKGROUND, 0));
    InitPreviewDescriptor(&editor->backgroundLayer, &editor->backgroundCanvas, 0x27, 2);
    SetupSpriteTileOffset(&editor->backgroundLayer);
}

/* When an object frame is edited, draws the frame before the current one
 * (wrapping around) into onionSkin; with one frame only, clears it. */
void RenderPreviousFrameOnionSkin(GraphicsEditor *editor) {
    s32 previous;
    s32 frameCount;

    if (gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) {
        return;
    }
    frameCount = GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation);
    if (frameCount <= 1) {
        FillCanvas(&editor->onionSkin, 0);
        return;
    }
    editor->onionSkin.format = CANVAS_8BPP;
    InitFramePreviewCanvas(&editor->onionSkin, editor->objectSize);
    previous = gGraphicsEditFrame - 1;
    WrapValueToRange(&previous, 0, frameCount - 1);
    WritePackedTileRegion(&editor->onionSkin, GetGraphicsEditTargetData(editor, gGraphicsEditTarget, previous));
}

/* Puts main button 25 at its position from the layout table 02204784,
 * shifted 32 px right, and deactivates it. */
void PositionScrollWidget_021f34d0(GraphicsEditor *editor) {
    SetControlPositionAndRefresh(&editor->buttons[25], *(s16 *)(target_02204784 + 0x42), *(s16 *)(target_02204784 + 0x44));
    SetControlOffsetX(&editor->buttons[25], 0x20);
    editor->buttons[25].active = 0;
}
