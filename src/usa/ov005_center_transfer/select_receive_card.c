#include "wwdiy/center_calls.h"
extern void HighlightWiiCard(CenterScene *scene, int card);

/* The card "Receive" of the Wii menu. */
void SelectReceiveCard(CenterScene *scene, int card)
{
    scene->wiiChoice = CENTER_WII_RECEIVE;
    HighlightWiiCard(scene, card);
    return;
}
