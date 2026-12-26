#include "wwdiy/microgame_play.h"
#include "wwdiy/decls/main_graphics.h"

void StartPlaySession(MicrogamePlay *play);

/* Scene vtable slot 74 (onSessionStart): StartPlaySession. */
void CallSetupSceneObjectsB(MicrogamePlay *play) {
    StartPlaySession(play);
}

/* Step table entry PLAY_STEP_22: sets animation 2 on the sprite image of
 * openingPictures[0]. */
void ShowOpeningPictureAnimation2(MicrogamePlay *play) {
    SetSpriteAnimationIndex(play->openingPictures[0].image, 2);
}
