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
