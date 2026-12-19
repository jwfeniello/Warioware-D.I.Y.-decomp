/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TryProduct ov005_02202d18_usa_OpenTransferredItemScene
#define RequestSceneMode target_02002298
#define gSaveManagerHigh target_021cad24
#define gLid target_021a2b3c
#define gEditLock target_021a2c24
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayList target_020c0b74
#define gPlayListLength target_021a2cac
#define gPlayMode target_021a2c38
#define GetReceiveBuffer target_02202904
#define DoNothing_02027bb4 target_02027bb4
/* NAMES END */
#include "wwdiy/center_exchange.h"
#include "wwdiy/scene_manager.h"
extern "C" {
extern unsigned char gSaveManagerHigh[], target_0219f010[], gLid[];
extern int gEditLock, gPlayTempo, gPlayMaxLives, gPlayGame,
    gPlayHighScores, gPlayHighScoreCount, gPlaySet, gPlayRoundRule,
    gPlayList, gPlayListLength, gPlayMode;
CreationHeader *GetReceiveBuffer(CenterScene *, int kind, int *);
void DoNothing_02027bb4(), RequestSceneMode(void *manager, int mode);
}
#define WRITE_RECORD 0xb2c             /* SaveManagerHigh.writeRecord */
#define EDIT_LOCK_CENTER 5
#define PLAY_MODE_CENTER 7             /* play one game of the Center once */


/* "Try this out?": leaves the Center to play the product just received, still
 * in the receive buffer. A game is played once at normal speed, without lives
 * or scores; a record opens the player and a comic the reader. */
extern "C" void TryProduct(CenterScene *scene, int kind) {
  *(CreationHeader **)(gSaveManagerHigh + WRITE_RECORD) = GetReceiveBuffer(scene, kind, 0);
  target_0219f010[0xd3] = 0;
  gLid[5] |= 128;
  gEditLock = EDIT_LOCK_CENTER;
  switch (kind) {
  case SAVE_KIND_GAME:
    DoNothing_02027bb4();
    RequestSceneMode(scene->base.manager, SCENE_MODE_PLAY);
    gPlayTempo = 120;
    gPlayMaxLives = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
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
