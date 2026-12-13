/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneExitAnimation_021df058 ov013_021df058_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
/* NAMES END */
#include "wwdiy/record_home.h"

extern SceneCallback gNoCallback;
void PlayMotionWithCallback();

/* Clears the header sprite's animation callback (state 0, no callback)
 * and sets SceneBase.unknown24C5; SetSceneAnimCallbackPos_021df08c is the
 * counterpart that clears it. */
void StartSceneExitAnimation_021df058(RecordHome *home) {
    PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 0, gNoCallback);
    home->base.unknown24C5 = 1;
}
