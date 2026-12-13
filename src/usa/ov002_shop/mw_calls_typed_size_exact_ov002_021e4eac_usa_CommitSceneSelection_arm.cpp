/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndShopNotPlaced ov002_021e4eac_usa_CommitSceneSelection
#define gKeyInput target_020c975c
#define gSaveManager target_021a2d24
#define gEditLock target_021a2c24
#define ReturnToPreviousScene target_020022b0
#define gSaveWorkBuffer target_021a5d24
#define gShipShowIntro target_020c0b54
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define CloseSceneFileAndWaitDevice target_0202c1a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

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
void CloseSceneFileAndWaitDevice(u8 *, u8 *), ReturnToPreviousScene(void *);
}

/* Done callback of the fade after leaving without placing the item (step
 * 87): finishes the load into work buffer 0, ends the scene
 * (ReturnToPreviousScene), and reports gShopKind with "not placed" (0) to the
 * screen that opened the shop. When gEditLock is 3, gKeyInput's byte 0x78
 * is set. */
extern "C" void EndShopNotPlaced(ShopScene *scene) {
  CloseSceneFileAndWaitDevice(gSaveManager, gSaveWorkBuffer);
  ReturnToPreviousScene(scene->base.manager);
  int lock = gEditLock;
  int kind = gShopKind;
  gShipKind = kind;
  gShipPlaced = 0;
  gShipShowIntro = 0;
  if (lock == 3)
    gKeyInput.flag78 = 1;
}
