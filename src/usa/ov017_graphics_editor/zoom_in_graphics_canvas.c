typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/ov017_graphics_editor.h"
#define NULL 0

extern s32 gTypeInfoCDisplayObject; /* RTTI descriptors for __dynamic_cast */
extern s32 gTypeInfoCSprite;
extern s16 ZoomInGraphicsCanvas_data_021ff8e4[]; /* sound per zoom level index */
void *__dynamic_cast(void *, s32 *, s32 *, s32);
s32 GetZoomLevelIndex(GraphicsEditor *); /* 0-4 for zoom 1, 2, 4, 8, 16 */
void PlaySoundEffect(GraphicsSound *, s32);
void SetSpriteAnimationIndex(void *, s16);
void PushAnimationChangeKeyframe(void *, s32, s32);
void ClearMotion(void *);
void ShowTimedButtonHint(GraphicsEditor *, void *, s32, s32);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);
void SetZoomLevelIcon(GraphicsEditor *);

/* Zoom in button: at zoomMax shows the refusal prompt and sound 3.
 * Otherwise sets zoomChanged, hides the brush panel if no zoom animation
 * runs (keeping its state in brushPanelSetting), doubles the zoom with
 * zoomScale probably moving from the old zoom in steps of zoomStep, plays the
 * button's animation (0xCE when zoomMax is reached, else 0xCC), clamps the
 * zoom, updates the zoom icon and shows the prompt and sound of the new
 * level. At zoomMin it first re-enables the zoom out button's icon (0xD1). */
void ZoomInGraphicsCanvas(GraphicsEditor *editor, GraphicsWidget *button) {
    void *entry;

    if (editor->zoom == editor->zoomMin) {
        SetSpriteAnimationIndex(editor->buttons[27].image, 0xD1);
    }
    if (editor->zoom >= editor->zoomMax) {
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
    editor->zoomStep = (editor->zoom << 0xC) / 8;
    editor->zoom *= 2;
    if (editor->zoomMax > editor->zoom) {
        ClearMotion(((GraphicsWidget *)entry)->motion);
        PushAnimationChangeKeyframe(((GraphicsWidget *)entry)->motion, 0, 0xCC);
    } else {
        ClearMotion(((GraphicsWidget *)entry)->motion);
        PushAnimationChangeKeyframe(((GraphicsWidget *)entry)->motion, 0, 0xCE);
    }
    ClampInt_021e4664(&editor->zoom, editor->zoomMin, editor->zoomMax);
    SetZoomLevelIcon(editor);
    ShowTimedButtonHint(editor, button, GetZoomLevelIndex(editor), 0);
    PlaySoundEffect(&editor->soundEffects, ZoomInGraphicsCanvas_data_021ff8e4[GetZoomLevelIndex(editor)]);
}
