/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMakerSlotLabel ov008_021e2ad4_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/makermatic.h"

void SetSpriteAnimationIndex(void *image, short animation);

/* Shows the slot label once the label sprite has slid in
 * (MAKERMATIC_CB_SHOW_LABEL): its animation becomes the label's and the
 * sprite is made active; nothing while there is no label. */
void ShowMakerSlotLabel(MakerMatic *scene) {
    if (gMakerMaticLabel == 0) {
        return;
    }
    SetSpriteAnimationIndex(scene->slotButtons[MAKERMATIC_SLOT_LABEL].image,
                            (short)(gMakerMaticLabel + MAKERMATIC_LABEL_ANIMATION));
    scene->slotButtons[MAKERMATIC_SLOT_LABEL].active = 1;
}
