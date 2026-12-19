/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWiiCards ov005_021e8744_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Shows the cards "Ship" and "Receive" unpressed. */
void ResetWiiCards(CenterScene *scene) {
    unsigned int card;

    card = CENTER_CARD_SHIP;
    do {
        HighlightControl(scene, (card * 0x170) + (char *)scene->cards, 0, 1);
        card += 1;
    } while (card <= CENTER_CARD_RECEIVE);
}
