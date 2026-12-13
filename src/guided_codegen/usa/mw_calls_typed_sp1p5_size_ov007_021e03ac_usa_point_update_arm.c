/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordExitButton ov007_021e03ac_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/record_player.h"

extern SceneCallback gRecordPlayerCallbacks[];
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

/* Press handler of the exit button: starts the screen fade, whose `done`
 * callback (RECORD_CB_EXIT, ShutdownSceneAndExit) leaves the screen. */
void PressRecordExitButton(RecordPlayer *player, RecordSprite *button) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) player, button, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) &player->fade, 2, 0x10, 1, (s8) outgoing_0);
    RECORD_SET_CALLBACK(player->fade.done, RECORD_CB_EXIT);
}
