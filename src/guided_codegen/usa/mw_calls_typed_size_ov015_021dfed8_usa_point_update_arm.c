/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressPlayJobButton ov015_021dfed8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

/* A callback as two words (function, adjustment). */
typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
/* Probably the sound system (ResetMenuSoundState). */
extern s32 target_020ca010;
extern CallbackWords gJobEditorCallbacks[];
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

/* The play button (JOB_BUTTON_PLAY): fades the screen out and then plays
 * the job's game (JOB_CB_PLAY). */
void PressPlayJobButton(JobEditor *editor, SceneSprite *button) {
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    ShowControlWithParams(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_PLAY].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_PLAY].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
