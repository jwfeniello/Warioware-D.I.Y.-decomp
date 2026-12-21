#include "wwdiy/center_calls.h"

/* Shows the three cards of the first menu unpressed. */
void ResetConnectCards(CenterScene *scene) {
    unsigned int card;

    card = CENTER_CARD_WII;
    do {
        HighlightControl(scene, (card * 0x170) + (char *)scene->cards, 0, 1);
        card += 1;
    } while (card <= CENTER_CARD_WFC);
}
