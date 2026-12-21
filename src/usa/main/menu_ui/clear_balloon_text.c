#include "wwdiy/menu_ui.h"

void ResetBalloonText();

/* Ends the balloon's text and closes the balloon
 * (ResetBalloonText). */
void ClearBalloonText(TutorialBalloon *balloon) {
    balloon->flags = (unsigned char)(balloon->flags & ~4); /* BalloonBits.done */
    ResetBalloonText(balloon);
}
