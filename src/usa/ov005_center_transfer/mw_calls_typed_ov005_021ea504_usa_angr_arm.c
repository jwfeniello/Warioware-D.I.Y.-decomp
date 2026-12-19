/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectStoreCard ov005_021ea504_usa_angr
#define HighlightWfcCard target_021ea6ac
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "NinSoft Store". */
void SelectStoreCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_STORE;
    HighlightWfcCard(scene, card);
    return;
}
