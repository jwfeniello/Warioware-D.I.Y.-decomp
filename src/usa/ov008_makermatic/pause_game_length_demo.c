#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_graphics.h"


#define RUNNER_ANIM_WAIT 0x79
#define RUNNER_WAIT_FRAMES 15

/* The length demonstration's second step (MAKERMATIC_CB_LENGTH_DEMO_WAIT):
 * the runner shows animation 121 for 15 frames, then
 * MAKERMATIC_CB_LENGTH_DEMO_MOVE. */
void PauseGameLengthDemo(MakerMatic *scene) {
    SetSpriteAnimationIndex(scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER].image, RUNNER_ANIM_WAIT);
    StartMotionDelay(&scene->lengthList, RUNNER_WAIT_FRAMES);
    MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO_MOVE);
}
