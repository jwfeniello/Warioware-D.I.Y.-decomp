#include "wwdiy/menu_ui.h"

/* Sets where the balloon's lines start: 2 pixels from the left end of the
 * balloon, which for the right speaker lies to the right by the tiles the
 * balloon does not use; puts the pen there. */
void ResetBalloonPen(TutorialBalloon *balloon) {
    balloon->penStartX = 2;
    if (balloon->speaker != BALLOON_SPEAKER_LEFT) {
        balloon->penStartX += (BALLOON_MAX_WIDTH - balloon->fullWidth) * 8;
    }
    balloon->penX = (unsigned short)balloon->penStartX;
}
