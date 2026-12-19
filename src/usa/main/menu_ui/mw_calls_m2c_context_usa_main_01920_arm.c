/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearBalloonText main_02044c94_usa_context
#define UpdateMessageScrollPosition target_02044bfc
/* NAMES END */
#include "wwdiy/menu_ui.h"

void UpdateMessageScrollPosition();

/* Ends the balloon's text and closes the balloon
 * (UpdateMessageScrollPosition). */
void ClearBalloonText(TutorialBalloon *balloon) {
    balloon->flags = (unsigned char)(balloon->flags & ~4); /* BalloonBits.done */
    UpdateMessageScrollPosition(balloon);
}
