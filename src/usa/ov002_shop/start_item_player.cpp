typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int gShopKind, gEditLock;
void FinishCreationLoad(u8 *, u8 *), WriteSaveAndWait(u8 *),
    RequestSceneMode(void *, int);
}
extern "C" {
extern int gPlayHighScores, gPlayHighScoreCount;
void ResetPlaySettings(ShopScene *);
int GetSlotBestScores(u8 *, int, int), GetBuiltinBestScores(u8 *, int, int);
}

/* Done callback of the closing transition after a play button (steps 36
 * and 39): finishes the load into work buffer 0, makes it the creation to
 * write (SaveManager.writeRecord), saves when the save is dirty, and
 * requests the player of gShopKind. For a game it also resets the play
 * settings (ResetPlaySettings) and points gPlayHighScores at the
 * item's three scores (shownEntry; the primary table when
 * SaveManager.loadSource at gSaveManagerHigh + 0xB10 is 0, else the
 * secondary one). gEditLock is set to 1. */
extern "C" void StartItemPlayer(ShopScene *scene) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  FinishCreationLoad(gSaveManager, data);
  *(u8 **)(gSaveManagerHigh + 0xb2c) = data;
  if (gSaveManagerHigh[0xb08]) /* SaveManager.dirty */
    WriteSaveAndWait(gSaveManager);
  switch (gShopKind) {
  case 0:
  default:
    RequestSceneMode(scene->base.manager, SHOP_MODE_PLAY_GAME);
    {
      ResetPlaySettings(scene);
      int scores;
      int entry = scene->shownEntry;
      switch (*(int *)(gSaveManagerHigh + 0xb10)) {
      case 0:
        scores = GetSlotBestScores(gSaveManager, 0, entry);
        break;
      case 1:
      default:
        scores = GetBuiltinBestScores(gSaveManager, 0, entry);
        break;
      }
      gPlayHighScores = scores;
      gPlayHighScoreCount = 3;
    }
    break;
  case 1:
    RequestSceneMode(scene->base.manager, SHOP_MODE_PLAY_RECORD);
    break;
  case 2:
    RequestSceneMode(scene->base.manager, SHOP_MODE_READ_COMIC);
    break;
  }
  gEditLock = 1;
}
