#include "wwdiy/microgame_play.h"

void SetSpriteAnimationIndex(void *image, int animation);
void StartPlaySession(MicrogamePlay *play);

/* Scene vtable slot 74 (onSessionStart): StartPlaySession. */
void CallSetupSceneObjectsB(MicrogamePlay *play) {
    StartPlaySession(play);
}

/* Step table entry PLAY_STEP_22: sets animation 2 on the sprite image of
 * openingPictures[0]. */
void SetAnimation2(MicrogamePlay *play) {
    SetSpriteAnimationIndex(play->openingPictures[0].image, 2);
}
