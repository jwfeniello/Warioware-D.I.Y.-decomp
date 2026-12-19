/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectWarehouseCard ov005_021ea4ec_usa_angr
#define HighlightWfcCard target_021ea6ac
/* NAMES END */
#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "Warehouse" of the Wi-Fi menu. */
void SelectWarehouseCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_WAREHOUSE;
    HighlightWfcCard(scene, card);
    return;
}
