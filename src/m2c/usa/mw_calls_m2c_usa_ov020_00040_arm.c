/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetupSceneObjectsB ov020_021df2f8_usa_m2c
#define SetAnimation2 ov020_021e41ac_usa_m2c
#define StartPlaySession target_021e32fc
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/microgame_play.h"

void SetSpriteAnimationIndex(void *image, int animation);
void StartPlaySession(MicrogamePlay *play);

/* Scene vtable slot 74 (onSessionStart): StartPlaySession. */
void CallSetupSceneObjectsB(MicrogamePlay *play) {
    StartPlaySession(play);
}

/* Step table entry PLAY_STEP_22: sets animation 2 on the sprite image of
 * widgets7114[0]. */
void SetAnimation2(MicrogamePlay *play) {
    SetSpriteAnimationIndex(play->widgets7114[0].image, 2);
}
