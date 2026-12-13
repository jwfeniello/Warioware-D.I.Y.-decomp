/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndShopPlaced ov002_021e4f28_usa_CommitSceneSelection
#define gSaveManager target_021a2d24
#define gKeyInput target_020c975c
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
extern u8 gSaveManager[], gSaveWorkBuffer[], gKeyInput[], gShipShowIntro;
extern int gEditLock, gShopKind, gShipKind, gShipPlaced;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), ReturnToPreviousScene(void *);
}

/* Done callback of the fade after the item was placed (step 85, from
 * ShowShopRecordResultPrompt): finishes the load into work buffer 0, ends
 * the scene (ReturnToPreviousScene), and reports gShopKind with "placed" (1)
 * to the screen that opened the shop. When gEditLock is 3, gKeyInput's
 * byte 0x78 is set. */
extern "C" void EndShopPlaced(ShopScene *scene) {
  CloseSceneFileAndWaitDevice(gSaveManager, gSaveWorkBuffer);
  ReturnToPreviousScene(scene->base.manager);
  int lock = gEditLock;
  int kind = gShopKind;
  gShipKind = kind;
  gShipPlaced = 1;
  gShipShowIntro = 1;
  if (lock == 3)
    gKeyInput[0x78] = 1;
}
