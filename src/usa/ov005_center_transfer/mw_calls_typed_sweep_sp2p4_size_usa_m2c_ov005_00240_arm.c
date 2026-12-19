/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWfcCards ov005_021ea668_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Shows the four cards of the Wi-Fi menu unpressed. */
void ResetWfcCards(CenterScene *scene) {
    unsigned int card;

    card = CENTER_CARD_WAREHOUSE;
    do {
        HighlightControl(scene, (card * 0x170) + (char *)scene->cards, 0, 1);
        card += 1;
    } while (card <= CENTER_CARD_FRIEND_SETTINGS);
}
