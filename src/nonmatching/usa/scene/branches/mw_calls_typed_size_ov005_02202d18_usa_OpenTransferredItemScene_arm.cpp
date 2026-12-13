/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferredItemScene ov005_02202d18_usa_OpenTransferredItemScene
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
#define GetTransferBuffer_02202904 target_02202904
#define DoNothing_02027bb4 target_02027bb4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], target_0219f010[], gLid[];
extern int gEditLock, gPlayTempo, gPlayMaxLives, gPlayGame,
    gPlayHighScores, gPlayHighScoreCount, gPlaySet, gPlayRoundRule,
    gPlayList, gPlayListLength, gPlayMode;
void *GetTransferBuffer_02202904(u8 *, int, int *);
void DoNothing_02027bb4(), RequestSceneMode(void *, int);
}

extern "C" void OpenTransferredItemScene(u8 *s, int type) {
  *(void **)(gSaveManagerHigh + 0xb2c) = GetTransferBuffer_02202904(s, type, 0);
  target_0219f010[0xd3] = 0;
  gLid[5] |= 128;
  gEditLock = 5;
  switch (type) {
  case 0:
    DoNothing_02027bb4();
    RequestSceneMode(*(void **)(s + 16), 19);
    gPlayTempo = 120;
    gPlayMaxLives = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMode = 7;
    break;
  case 1:
    RequestSceneMode(*(void **)(s + 16), 25);
    break;
  case 2:
    RequestSceneMode(*(void **)(s + 16), 27);
    break;
  }
}