/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartItemEditor ov002_021e4b24_usa_StartSelectedMenuSequence
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define RequestSceneMode target_02002298
#define gEditLock target_021a2c24
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int gShopKind, gEditLock;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), CommitSaveWithWorkerSync(u8 *),
    RequestSceneMode(void *, int);
}

/* Done callback of the closing transition after a shelf item's edit
 * button (step 123): finishes the load into work buffer 0, makes it the
 * creation to write (SaveManager.writeRecord at gSaveManagerHigh + 0xB2C),
 * saves when the save is dirty, and requests the editor of gShopKind:
 * the microgame maker, the record maker or ov014 (comics). gEditLock is
 * set to 1. */
extern "C" void StartItemEditor(ShopScene *scene) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  CloseSceneFileAndWaitDevice(gSaveManager, data);
  *(u8 **)(gSaveManagerHigh + 0xb2c) = data;
  if (gSaveManagerHigh[0xb08]) /* SaveManager.dirty */
    CommitSaveWithWorkerSync(gSaveManager);
  switch (gShopKind) {
  case 0:
  default:
    RequestSceneMode(scene->base.manager, SHOP_MODE_EDIT_GAME);
    break;
  case 1:
    RequestSceneMode(scene->base.manager, SHOP_MODE_EDIT_RECORD);
    break;
  case 2:
    RequestSceneMode(scene->base.manager, SHOP_MODE_EDIT_COMIC);
    break;
  }
  gEditLock = 1;
}
