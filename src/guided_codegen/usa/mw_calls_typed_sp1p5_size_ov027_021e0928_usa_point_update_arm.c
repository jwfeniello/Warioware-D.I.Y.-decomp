/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordDjExitButton ov027_021e0928_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef signed char s8;
#include "wwdiy/record_dj.h"

extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

/* Press handler of the exit button (RECORD_DJ_CB_PRESS_EXIT): fades the
 * screen out; when the fade ends it runs ShutdownSceneAndExit_021e100c
 * (RECORD_DJ_CB_EXIT), which leaves the screen. */
void PressRecordDjExitButton(RecordDj *dj, RecordDjSprite *button) {
    ActivateButtonAndPlaySound(dj, button, 0U, 1, 0);
    ShowControlWithParams(&dj->fade, SCENE_FADE_OUT, RECORD_DJ_FADE_FRAMES, 1, (s8) 1);
    RECORD_DJ_SET_CALLBACK(dj->fade.done, RECORD_DJ_CB_EXIT);
}
