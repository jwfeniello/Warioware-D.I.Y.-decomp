#include "wwdiy/center_calls.h"
extern void HighlightWfcCard(CenterScene *scene, MenuSprite *card);

/* The card "Warehouse" of the Wi-Fi menu. */
void SelectWarehouseCard(CenterScene *scene, MenuSprite *card)
{
    scene->wfcChoice = CENTER_WFC_WAREHOUSE;
    HighlightWfcCard(scene, card);
    return;
}
