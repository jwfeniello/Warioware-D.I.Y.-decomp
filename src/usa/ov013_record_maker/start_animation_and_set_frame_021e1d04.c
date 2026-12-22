#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_graphics.h"

extern SceneCallback gNoCallback;
void PlayMotionWithCallback();

/* Runs when the header sprite has slid in (HOME_HANDLER_HEADER_SHOWN):
 * sets its animation state 1 with no callback and shows the header of the
 * current page. */
void StartAnimationAndSetFrame_021e1d04(RecordHome *home) {
    PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 1, gNoCallback);
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_HEADER].image, (short)(home->page + HOME_HEADER_ANIMATION));
}
