#include "wwdiy/center.h"
extern int gCenterCrateKind, gCenterCrateSlot;
extern int gCenterCrateHeaders;

/* GetCrateItemTitle: the title of the product in the selected slot of the
 * open crate (CreationHeader.title; the byte after its 24 characters is
 * cleared first). */
int ov005_021ee154_usa_ast(CenterScene *scene)
{
    int header;
    header = gCenterCrateKind * (CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE);
    header = (gCenterCrateHeaders + header) + gCenterCrateSlot * SAVE_HEADER_SIZE;
    ((CreationHeader *)header)->title[SAVE_GAME_NAME_BYTES - 1] = 0;
    return (int)((CreationHeader *)header)->title;
}
