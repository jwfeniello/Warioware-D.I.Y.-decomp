/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetZoomLevelIcon ov017_021f3518_usa_m2c_sweep_sp2p4_byte
#define UpdateFrameOverlayButton ov017_021f39f8_usa_m2c_sweep_sp2p4_byte
#define SetCanvasScrollButtonsVisible ov017_021f3a64_usa_m2c_sweep_sp2p4_byte
#define UpdateOptionToolIcon ov017_021f4250_usa_m2c_sweep_sp2p4_byte
#define UpdateTextToolIcon ov017_021f429c_usa_m2c_sweep_sp2p4_byte
#define UpdateStampToolIcon ov017_021f42e8_usa_m2c_sweep_sp2p4_byte
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define GetObjectArtFrameCount target_02031458
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetSpriteAnimationIndex(void *, s16);
void UpdateAnimationTimer(void *);
void SetControlVisibility(GraphicsWidget *, s32);
void SetEntryAnimation(GraphicsWidget *, u32, u32);
s32 GetObjectArtFrameCount(u8 *, s32, s32); /* frame count of an animation */
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */

/* Shows the zoom level on main button 4: animation 0-4 for zoom 1, 2, 4,
 * 8, 16. */
void SetZoomLevelIcon(GraphicsEditor *editor) {
    s32 zoom;

    zoom = editor->zoom;
    switch (zoom) {
    case 1:
        SetEntryAnimation(&editor->buttons[4], 0U, 0U);
        return;
    case 2:
        SetEntryAnimation(&editor->buttons[4], 0U, 1U);
        return;
    case 4:
        SetEntryAnimation(&editor->buttons[4], 0U, 2U);
        return;
    case 8:
        SetEntryAnimation(&editor->buttons[4], 0U, 3U);
        return;
    case 16:
        SetEntryAnimation(&editor->buttons[4], 0U, 4U);
        return;
        return;
    }
}

/* Frame widget 11, probably the onion skin button: animation 4 (off) for
 * a one-frame animation, else animation onionSkinShown. */
void UpdateFrameOverlayButton(GraphicsEditor *editor) {
    if (GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) <= 1) {
        SetEntryAnimation(&editor->frameWidgets[11], 0U, 4U);
        return;
    }
    SetEntryAnimation(&editor->frameWidgets[11], editor->onionSkinShown, 0U);
}

/* Shows frame widgets 14-17 while backgroundShown is set and the image is
 * at most 64 screen pixels high at the current zoom; hides them otherwise. */
void SetCanvasScrollButtonsVisible(GraphicsEditor *editor) {
    s32 visible;

    if ((editor->backgroundShown != 0) && (editor->imageHeight * editor->zoomScale / 4096 <= 0x40)) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility(&editor->frameWidgets[14], visible);
    SetControlVisibility(&editor->frameWidgets[15], visible);
    SetControlVisibility(&editor->frameWidgets[16], visible);
    SetControlVisibility(&editor->frameWidgets[17], visible);
}

/* The next three show a tool page's sub-panel state on the tool icon
 * (toolPanel[3]): animation value * 4 + 0x47, plus 1 when the toggle is
 * set. */

/* Tools other than stamp and text: optionToggle, optionValue. */
void UpdateOptionToolIcon(GraphicsEditor *editor) {
    s16 icon;
    s32 base;

    base = editor->optionValue * 4;
    if (editor->optionToggle != 0) {
        icon = base + 0x48;
    } else {
        icon = base + 0x47;
    }
    UpdateAnimationTimer(editor->toolPanel[3].motion);
    SetSpriteAnimationIndex(editor->toolPanel[3].image, icon);
}

/* Text tool: textToggle, textValue. */
void UpdateTextToolIcon(GraphicsEditor *editor) {
    s16 icon;
    s32 base;

    base = editor->textValue * 4;
    if (editor->textToggle != 0) {
        icon = base + 0x48;
    } else {
        icon = base + 0x47;
    }
    UpdateAnimationTimer(editor->toolPanel[3].motion);
    SetSpriteAnimationIndex(editor->toolPanel[3].image, icon);
}

/* Stamp tool: stampFlip, stampRotation. */
void UpdateStampToolIcon(GraphicsEditor *editor) {
    s16 icon;
    s32 base;

    base = editor->stampRotation * 4;
    if (editor->stampFlip != 0) {
        icon = base + 0x48;
    } else {
        icon = base + 0x47;
    }
    UpdateAnimationTimer(editor->toolPanel[3].motion);
    SetSpriteAnimationIndex(editor->toolPanel[3].image, icon);
}
