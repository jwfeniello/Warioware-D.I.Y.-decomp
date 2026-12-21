typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. The
 * three results the shop leaves for the screen that opened it: the kind
 * (data_021a2c90) and probably whether the item was placed (data_021a2ca0 and the
 * byte data_020c0b54). */
extern u8 gSaveManager[], gSaveWorkBuffer[], gKeyInput[], gShipShowIntro;
extern int gEditLock, gShopKind, gShipKind, gShipPlaced;
void FinishCreationLoad(u8 *, u8 *), ReturnToPreviousScene(void *);
}

/* Done callback of the fade after the item was placed (step 85, from
 * ShowShopRecordResultPrompt): finishes the load into work buffer 0, ends
 * the scene (ReturnToPreviousScene), and reports gShopKind with "placed" (1)
 * to the screen that opened the shop. When gEditLock is 3, gKeyInput's
 * byte 0x78 is set. */
extern "C" void EndShopPlaced(ShopScene *scene) {
  FinishCreationLoad(gSaveManager, gSaveWorkBuffer);
  ReturnToPreviousScene(scene->base.manager);
  int lock = gEditLock;
  int kind = gShopKind;
  gShipKind = kind;
  gShipPlaced = 1;
  gShipShowIntro = 1;
  if (lock == 3)
    gKeyInput[0x78] = 1;
}
