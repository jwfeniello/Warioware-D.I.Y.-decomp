/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PauseGameLengthDemo ov008_021e25b4_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"

void SetSpriteAnimationIndex(void *image, short animation);
void RestartControlAnimation(void *control, unsigned short frames);

#define RUNNER_ANIM_WAIT 0x79
#define RUNNER_WAIT_FRAMES 15

/* The length demonstration's second step (MAKERMATIC_CB_LENGTH_DEMO_WAIT):
 * the runner shows animation 121 for 15 frames, then
 * MAKERMATIC_CB_LENGTH_DEMO_MOVE. */
void PauseGameLengthDemo(MakerMatic *scene) {
    SetSpriteAnimationIndex(scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER].image, RUNNER_ANIM_WAIT);
    RestartControlAnimation(&scene->lengthList, RUNNER_WAIT_FRAMES);
    MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO_MOVE);
}
