#include "wwdiy/center_exchange.h"
#include "wwdiy/scene_manager.h"
#include "wwdiy/save_access.h"
extern "C" {
/* data_0219f010 (layout unknown): a byte array would be loaded earlier. */
extern int target_0219f010;
#define SOUND_BUSY(system) ((unsigned char *)&(system))[0xd3]
extern unsigned char gLid[];           /* LidState; byte 5 bit 7 is pauseWhenOff */
extern int gEditLock, gPlayTempo, gPlayMaxLives, gPlayGame,
    gPlayHighScores, gPlayHighScoreCount, gPlaySet, gPlayRoundRule,
    gPlayList, gPlayListLength, gPlayMode;
CreationHeader *GetReceiveBuffer(CenterScene *, int kind, int *);
void UnusedTransferHook(), RequestSceneMode(void *manager, int mode);
}
#define EDIT_LOCK_CENTER 5
#define PLAY_MODE_CENTER 7             /* play one game of the Center once */

/* "Try this out?": leaves the Center to play the product just received, still
 * in the receive buffer. A game is played once at normal speed, without lives
 * or scores; a record opens the player and a comic the reader. */
extern "C" void TryProduct(CenterScene *scene, int kind) {
  gSaveManager.EditedGameSlot() = (u8 *)GetReceiveBuffer(scene, kind, 0);
  SOUND_BUSY(target_0219f010) = 0;
  gEditLock = EDIT_LOCK_CENTER;
  gLid[5] = gLid[5] | 0x80;
  switch (kind) {
  case SAVE_KIND_GAME:
    UnusedTransferHook();
    RequestSceneMode(scene->base.manager, SCENE_MODE_PLAY);
    gPlayMaxLives = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayTempo = 120;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMode = PLAY_MODE_CENTER;
    break;
  case SAVE_KIND_RECORD:
    RequestSceneMode(scene->base.manager, SCENE_MODE_RECORD_DJ);
    break;
  case SAVE_KIND_COMIC:
    RequestSceneMode(scene->base.manager, SCENE_MODE_COMIC_PLAYER);
    break;
  }
}
