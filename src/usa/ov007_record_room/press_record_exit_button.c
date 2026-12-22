typedef int s32;
typedef signed char s8;
#include "wwdiy/record_player.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"

extern SceneCallback gRecordPlayerCallbacks[];

/* Press handler of the exit button: starts the screen fade, whose `done`
 * callback (RECORD_CB_EXIT, ShutdownSceneAndExit) leaves the screen. */
void PressRecordExitButton(RecordPlayer *player, RecordSprite *button) {

    ShowButtonStateAndPlaySound(player, button, 0U, 1, 0);
    StartDisplayFade(&player->fade, 2, 0x10, 1, (s8) 1);
    RECORD_SET_CALLBACK(player->fade.done, RECORD_CB_EXIT);
}
