/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetBalloonPen main_02045c58_usa_m2c_records_sweep_sp2p4_natural_s
/* NAMES END */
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
