/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MessageWindowNewLine main_02043d08_usa_m2c
#define GetBalloonLeft main_02045cd4_usa_m2c
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* A newline in the message window; nothing at the start of a line. */
void MessageWindowNewLine(MessageWindow *window) {
    if (window->penX > 0) {
        window->penX = 0;
        window->penY = (short)(window->penY + MESSAGE_WINDOW_LINE_HEIGHT);
    }
}

/* Where the balloon's picture starts in its 24-tile image, in pixels: the
 * right speaker's balloon is aligned to the right end. */
int GetBalloonLeft(TutorialBalloon *balloon) {
    if (balloon->speaker == BALLOON_SPEAKER_LEFT) {
        return 8;
    }
    return ((BALLOON_MAX_WIDTH - balloon->fullWidth) * 8) + 8;
}
