/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishGraphicsToolStep_021f4ea4 ov017_021f4ea4_usa_copies
#define SetEntryAnimation target_02011960
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define gNoCallback target_020bfc00
#define gGraphicsEditFrame target_021a2c88
#define PlaySoundEffect target_02005ba4
#define FreeEditorBuffers target_020167d0
#define HideEditorPanelWithMotion target_02039864
#define UpdateUndoButton target_021f3434
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
extern s32 gGraphicsEditFrame; /* frame being edited */
void PlaySoundEffect(GraphicsSound *, s32);
void StopSoundHandle_02005be0(GraphicsSound *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetEntryAnimation(GraphicsWidget *, s32, s32);
void FreeEditorBuffers(GraphicsCanvas *);
void HideEditorPanelWithMotion(GraphicsEditor *);
void UpdateUndoButton(GraphicsEditor *);

#define TOOL_ERASER 9 /* tool 9, probably the eraser */
#define SWEEP_SPRITE 0x6A

/* Ends a running canvas effect (effectRunning): frees the effect buffers
 * of the current frame's canvas, clears the scene's per-frame callback,
 * updates the undo button and turns it on, closes the tool 9 panel, resets
 * buttons[12]-[15] and the sweep sprites, plays sound 6 and stops the tool
 * and stroke sounds. Returns 1 if an effect was ended, else 0. */
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor) {
    if (editor->effectRunning != 0) {
        FreeEditorBuffers(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
        editor->effectRunning = 0U;
        editor->updateCallback = gNoCallback;
        UpdateUndoButton(editor);
        editor->buttons[BUTTON_UNDO].active = 1;
        if (editor->toolGroup.selected == TOOL_ERASER) {
            HideEditorPanelWithMotion(editor);
        }
        SetEntryAnimation(&editor->buttons[12], 0, 0);
        SetEntryAnimation(&editor->buttons[13], 0, 0);
        SetEntryAnimation(&editor->buttons[14], 0, 0);
        SetEntryAnimation(&editor->buttons[15], 0, 0);
        SetSpriteAnimationIndex(editor->sweepWidgets[0].image, SWEEP_SPRITE);
        SetSpriteAnimationIndex(editor->sweepWidgets[1].image, SWEEP_SPRITE);
        PlaySoundEffect(&editor->soundEffects, 6);
        StopSoundHandle_02005be0(&editor->toolSound, 0);
        StopSoundHandle_02005be0(&editor->strokeSound, 0);
        return 1;
    }
    return 0;
}
