#include "wwdiy/center_calls.h"
extern void HighlightWiiCard(CenterScene *scene, int card);

/* The card "Ship" of the Wii menu. */
void SelectShipCard(CenterScene *scene, int card)
{
    scene->wiiChoice = CENTER_WII_SHIP;
    HighlightWiiCard(scene, card);
    return;
}
