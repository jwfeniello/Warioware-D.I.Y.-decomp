/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectShipCard ov005_021e8620_usa_angr
#define HighlightWiiCard target_021e8788
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWiiCard(CenterScene *scene, int card);

/* The card "Ship" of the Wii menu. */
void SelectShipCard(CenterScene *scene, int card)
{
    scene->wiiChoice = CENTER_WII_SHIP;
    HighlightWiiCard(scene, card);
    return;
}
