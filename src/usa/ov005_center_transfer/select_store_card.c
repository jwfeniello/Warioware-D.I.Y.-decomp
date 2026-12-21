#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "NinSoft Store". */
void SelectStoreCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_STORE;
    HighlightWfcCard(scene, card);
    return;
}
