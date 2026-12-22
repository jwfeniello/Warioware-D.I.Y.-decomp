typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
void FinishCreationLoad(u8 *, u8 *);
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
