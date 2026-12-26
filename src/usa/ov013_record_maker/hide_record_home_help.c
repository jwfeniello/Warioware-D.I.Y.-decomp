#include "wwdiy/record_home.h"

extern SceneCallback gNoCallback;
void PlayMotionWithCallback();

/* Clears the header sprite's animation callback (state 0, no callback)
 * and sets SceneBase.unknown24C5; ShowRecordHomeHelp is the
 * counterpart that clears it. */
void HideRecordHomeHelp(RecordHome *home) {
    PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 0, gNoCallback);
    home->base.unknown24C5 = 1;
}
