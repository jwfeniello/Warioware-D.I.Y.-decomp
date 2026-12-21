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
