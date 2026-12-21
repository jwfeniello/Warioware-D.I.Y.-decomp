typedef int s32;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

/* A callback as two words (function, adjustment). */
typedef struct CallbackWords { s32 function, adjust; } CallbackWords;
/* Probably the sound system (StopMusic). */
extern s32 gSound;
extern CallbackWords gJobEditorCallbacks[];
void StopMusic(void *, s32);
void StartDisplayFade(void *, s32, s32, s32, u8);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);

/* The play button (JOB_BUTTON_PLAY): fades the screen out and then plays
 * the job's game (JOB_CB_PLAY). */
void PressPlayJobButton(JobEditor *editor, SceneSprite *button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
    StopMusic(&gSound, 0x10);
    StartDisplayFade(&editor->fade, 2, 0x10, 1, 1);
    {
        CallbackWords done;
        done.function = gJobEditorCallbacks[JOB_CB_PLAY].function;
        done.adjust = gJobEditorCallbacks[JOB_CB_PLAY].adjust - SCENE_CALLBACK_ADJUST;
        *(CallbackWords *)&editor->fade.done = done;
    }
}
