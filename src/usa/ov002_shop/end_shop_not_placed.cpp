typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
/* data_021a5d24 = gSaveManager + 0x3000: SaveManager.workBuffers[0]. The
 * three results the shop leaves for the screen that opened it: the kind
 * (data_021a2c90) and probably whether the item was placed (data_021a2ca0 and the
 * byte data_020c0b54). */
extern u8 gSaveManager[], gSaveWorkBuffer[], gShipShowIntro;
/* gKeyInput, as far as this code uses it: the byte at 0x78. */
struct KeyInput { u8 pad[0x78]; u8 flag78; };
extern KeyInput gKeyInput;
extern int gEditLock, gShopKind, gShipKind, gShipPlaced;
void FinishCreationLoad(u8 *, u8 *);
}

/* Done callback of the fade after leaving without placing the item (step
 * 87): finishes the load into work buffer 0, ends the scene
 * (ReturnToPreviousScene), and reports gShopKind with "not placed" (0) to the
 * screen that opened the shop. When gEditLock is 3, gKeyInput's byte 0x78
 * is set. */
extern "C" void EndShopNotPlaced(ShopScene *scene) {
  FinishCreationLoad(gSaveManager, gSaveWorkBuffer);
  ReturnToPreviousScene(scene->base.manager);
  int lock = gEditLock;
  int kind = gShopKind;
  gShipKind = kind;
  gShipPlaced = 0;
  gShipShowIntro = 0;
  if (lock == 3)
    gKeyInput.flag78 = 1;
}
