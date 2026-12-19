/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCrateOwnerCards ov005_021ebcf4_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center.h"
void HighlightControl();

/* Draws the cards "Your Crates" and "Friends' Crates" unpressed. */
void ResetCrateOwnerCards(CenterScene *scene) {
    unsigned int card;

    card = CENTER_CARD_YOUR_CRATES;
    do {
        HighlightControl(scene, (card * sizeof(MenuSprite)) + (void *)scene->cards, 0, 1);
        card += 1;
    } while (card <= CENTER_CARD_FRIEND_CRATES);
}
