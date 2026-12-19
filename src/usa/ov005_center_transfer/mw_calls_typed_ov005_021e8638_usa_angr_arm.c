/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectReceiveCard ov005_021e8638_usa_angr
#define HighlightWiiCard target_021e8788
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWiiCard(CenterScene *scene, int card);

/* The card "Receive" of the Wii menu. */
void SelectReceiveCard(CenterScene *scene, int card)
{
    scene->wiiChoice = CENTER_WII_RECEIVE;
    HighlightWiiCard(scene, card);
    return;
}
