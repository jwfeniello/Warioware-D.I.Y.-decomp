/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartItemPlayer ov002_021e4bc8_usa_StartMenuSelectionDetail
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define RequestSceneMode target_02002298
#define gEditLock target_021a2c24
#define gPlayHighScores target_021a2c6c
#define ResetPlaySettings target_021ec758
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define CommitSaveWithWorkerSync target_0202c25c
#define gPlayHighScoreCount target_021a2c70
#define GetMenuDetailEntryPrimary target_0202a630
#define GetMenuDetailEntrySecondary target_0202a66c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int gShopKind, gEditLock;
void CloseSceneFileAndWaitDevice(u8 *, u8 *), CommitSaveWithWorkerSync(u8 *),
    RequestSceneMode(void *, int);
}
extern "C" {
extern int gPlayHighScores, gPlayHighScoreCount;
void ResetPlaySettings(ShopScene *);
int GetMenuDetailEntryPrimary(u8 *, int, int), GetMenuDetailEntrySecondary(u8 *, int, int);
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
  CloseSceneFileAndWaitDevice(gSaveManager, data);
  *(u8 **)(gSaveManagerHigh + 0xb2c) = data;
  if (gSaveManagerHigh[0xb08]) /* SaveManager.dirty */
    CommitSaveWithWorkerSync(gSaveManager);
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
        scores = GetMenuDetailEntryPrimary(gSaveManager, 0, entry);
        break;
      case 1:
      default:
        scores = GetMenuDetailEntrySecondary(gSaveManager, 0, entry);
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
