typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern u8 gSaveManagerHigh[];
void FinishCreationLoad(u8 *, u8 *);
}

/* Done callback of the closing transition after a shelf item's edit
 * button (step 123): finishes the load into work buffer 0, makes it the
 * creation to write (SaveManager.writeRecord at gSaveManagerHigh + 0xB2C),
 * saves when the save is dirty, and requests the editor of gShopKind:
 * the microgame maker, the record maker or ov014 (comics). gEditLock is
 * set to 1. */
extern "C" void StartItemEditor(ShopScene *scene) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  FinishCreationLoad(gSaveManager, data);
  *(u8 **)(gSaveManagerHigh + 0xb2c) = data;
  if (gSaveManagerHigh[0xb08]) /* SaveManager.dirty */
    WriteSaveAndWait(gSaveManager);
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
