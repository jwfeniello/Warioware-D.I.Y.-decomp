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
