typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/ov017_graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
extern s16 ZoomOutGraphicsCanvas_data_021ff8da[]; /* sound per zoom level index */
void *__dynamic_cast(void *, s32 *, s32 *, s32);
s32 GetZoomLevelIndex(GraphicsEditor *); /* 0-4 for zoom 1, 2, 4, 8, 16 */
void PlaySoundEffect(GraphicsSound *, s32);
void SetSpriteAnimationIndex(void *, s16);
void PushAnimationChangeKeyframe(void *, s32, s32);
void ClearMotion(void *);
void ShowTimedButtonHint(GraphicsEditor *, void *, s32, s32);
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
        ShowTimedButtonHint(editor, button, 0, 0);
        PlaySoundEffect(&editor->soundEffects, 3);
        return;
    }
    entry = button;
    editor->zoomChanged = 1;
    if (button != NULL) {
        entry = __dynamic_cast(button, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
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
        ClearMotion(((GraphicsWidget *)entry)->motion);
        PushAnimationChangeKeyframe(((GraphicsWidget *)entry)->motion, 0, 0xD0);
    } else {
        ClearMotion(((GraphicsWidget *)entry)->motion);
        PushAnimationChangeKeyframe(((GraphicsWidget *)entry)->motion, 0, 0xD2);
    }
    ClampInt_021e4664(&editor->zoom, editor->zoomMin, editor->zoomMax);
    SetZoomLevelIcon(editor);
    ShowTimedButtonHint(editor, button, GetZoomLevelIndex(editor) + 1, 0);
    PlaySoundEffect(&editor->soundEffects, ZoomOutGraphicsCanvas_data_021ff8da[GetZoomLevelIndex(editor)]);
}
