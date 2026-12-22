typedef int s32;
typedef signed char s8;
#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"


/* Press handler of the exit button (RECORD_DJ_CB_PRESS_EXIT): fades the
 * screen out; when the fade ends it runs ShutdownSceneAndExit_021e100c
 * (RECORD_DJ_CB_EXIT), which leaves the screen. */
void PressRecordDjExitButton(RecordDj *dj, RecordDjSprite *button) {
    ShowButtonStateAndPlaySound(dj, button, 0U, 1, 0);
    StartDisplayFade(&dj->fade, SCENE_FADE_OUT, RECORD_DJ_FADE_FRAMES, 1, (s8) 1);
    RECORD_DJ_SET_CALLBACK(dj->fade.done, RECORD_DJ_CB_EXIT);
}
