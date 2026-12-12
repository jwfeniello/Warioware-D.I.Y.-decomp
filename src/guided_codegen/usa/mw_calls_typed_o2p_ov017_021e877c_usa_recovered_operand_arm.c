/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomOutGraphicsCanvas ov017_021e877c_usa_recovered_operand
#define DynamicCast target_020b6384
#define GetZoomLevelIndex target_021f5e64
#define PlaySoundEffect target_02005ba4
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define AnimatePromptTextFromTable target_02037cf8
#define SetSpriteAnimationIndex target_0200aa2c
#define ClampInt_021e4664 target_021e4664
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define SetZoomLevelIcon target_021f3518
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#define NULL 0

extern s32 target_020c0544; /* RTTI descriptors for DynamicCast */
extern s32 target_020c0588;
extern s16 target_021ff8da[]; /* sound per zoom level index */
void *DynamicCast(void *, s32 *, s32 *, s32);
s32 GetZoomLevelIndex(GraphicsEditor *); /* 0-4 for zoom 1, 2, 4, 8, 16 */
void PlaySoundEffect(GraphicsSound *, s32);
void SetSpriteAnimationIndex(void *, s16);
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer(void *);
void AnimatePromptTextFromTable(GraphicsEditor *, void *, s32, s32);
void ClampInt_021e4664(s32 *, s32, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);
void SetZoomLevelIcon(GraphicsEditor *);

/* Zoom out button: ZoomInGraphicsCanvas the other way. Refuses at
 * zoomMin, halves the zoom, animates the button with 0xD2 when zoomMin is
 * reached (else 0xD0), and at zoomMax first re-enables the zoom in
 * button's icon (0xCD). The prompt is one entry after the zoom in one. */
void ZoomOutGraphicsCanvas(GraphicsEditor *editor, GraphicsWidget *button) {
    s32 half;
    void *entry;

    if (editor->zoom == editor->zoomMax) {
        SetSpriteAnimationIndex(editor->buttons[26].image, 0xCD);
    }
    if (editor->zoom <= editor->zoomMin) {
        AnimatePromptTextFromTable(editor, button, 0, 0);
        PlaySoundEffect(&editor->soundEffects, 3);
        return;
    }
    entry = button;
    editor->zoomChanged = 1;
    if (button != NULL) {
        entry = DynamicCast(button, &target_020c0544, &target_020c0588, -1);
    }
    if (editor->zoomScale == (editor->zoom << 0xC)) {
        editor->brushPanelSetting = editor->brushPanelShown;
        editor->brushPanelShown = 0;
        DrawGraphicsEditorBrushPanel_021f33b0(editor);
    }
    editor->zoomScale = editor->zoom << 0xC;
    half = editor->zoom / 2;
    editor->zoom = half;
    editor->zoomStep = ((0 - half) << 0xC) / 8;
    if (editor->zoom > editor->zoomMin) {
        UpdateAnimationTimer(((GraphicsWidget *)entry)->motion);
        StartAnimationSimple(((GraphicsWidget *)entry)->motion, 0, 0xD0);
    } else {
        UpdateAnimationTimer(((GraphicsWidget *)entry)->motion);
        StartAnimationSimple(((GraphicsWidget *)entry)->motion, 0, 0xD2);
    }
    ClampInt_021e4664(&editor->zoom, editor->zoomMin, editor->zoomMax);
    SetZoomLevelIcon(editor);
    AnimatePromptTextFromTable(editor, button, GetZoomLevelIndex(editor) + 1, 0);
    PlaySoundEffect(&editor->soundEffects, target_021ff8da[GetZoomLevelIndex(editor)]);
}
