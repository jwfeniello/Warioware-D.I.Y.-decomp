/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectCrateSlot ov005_021ee064_usa_SelectTransferGridWidget
#define QueueCanvasToVram target_01ff87cc
#define FocusCrateSlot target_021ede64
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern int gCenterCrateKind, gCenterCrateSlot;
void QueueCanvasToVram(void *, int, int), FocusCrateSlot(CenterScene *, MenuSprite *);
}

/* A door of the open crate was pressed: finds which of the kind's two slots
 * it is and selects it. Wipes the record numbers UpdateCratePage may have
 * written. */
extern "C" void SelectCrateSlot(CenterScene *scene, MenuSprite *pressed, int kind) {
    int slot = -1;
    int i = 0;
    int first = kind + CENTER_CARD_DOORS;
    for (; i < CENTER_CRATE_SLOTS; i++) {
        if (pressed == CENTER_ARRAY(scene, MenuSprite, cards) + (first + i * 3)) {
            slot = i;
            break;
        }
    }
    if (slot < 0 || slot >= CENTER_CRATE_SLOTS)
        return;
    if (gCenterCrateKind == kind && gCenterCrateSlot == slot)
        return;
    CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)
        ->clearArea(&scene->text28BD8.charCanvas, 0, 96, 0, 160, 16);
    QueueCanvasToVram(&scene->text28BD8, 22, 32);
    gCenterCrateKind = kind;
    gCenterCrateSlot = slot;
    FocusCrateSlot(scene, pressed);
}
