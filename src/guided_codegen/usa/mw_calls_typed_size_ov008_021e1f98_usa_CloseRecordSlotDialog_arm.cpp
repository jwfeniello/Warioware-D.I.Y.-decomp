/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelMakerName ov008_021e1f98_usa_CloseRecordSlotDialog
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
void SetAnimationActive(MakerMaticSprite *, int), RestartControlAnimation(Keyboard *, int);
}

/* The keyboard's cancel (MAKERMATIC_CB_NAME_CANCEL): after 8 frames the
 * slot screen comes back (MAKERMATIC_CB_NAME_CANCELLED); greys out the
 * keyboard's OK and random buttons, shows the chosen slot's label again
 * and sets the bottom buttons back. */
extern "C" void CancelMakerName(MakerMatic *scene) {
  RestartControlAnimation(&scene->keyboard, 8);
  MAKERMATIC_SET_CALLBACK(scene->keyboard.list.done, MAKERMATIC_CB_NAME_CANCELLED);
  SetAnimationActive((MakerMaticSprite *)&scene->keyboard.okButton, 0);
  SetAnimationActive((MakerMaticSprite *)&scene->keyboard.randomButton, 0);
  MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_GAME;
    break;
  case MAKERMATIC_KIND_RECORD:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_RECORD;
    break;
  case MAKERMATIC_KIND_COMIC:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_COMIC;
    break;
  }
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_IMPORT], 1);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_LABEL], 0);
}
