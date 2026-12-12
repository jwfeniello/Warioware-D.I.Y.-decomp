/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneModeSettings ov004_021e9df0_usa_ResetSceneModeSettings
#define gPlayTempo target_020c0b70
#define gPlayMode target_021a2c38
#define gPlayMaxLives target_021a2c44
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayList target_020c0b74
#define gPlayListLength target_021a2cac
#define gEditLock target_021a2c24
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gPlayTempo, gPlayMode, gPlayMaxLives, gPlayGame,
    gPlayHighScores, gPlayHighScoreCount, gPlaySet, gPlayRoundRule,
    gPlayList, gPlayListLength, gEditLock;
void RequestSceneMode(void *, int);
}

extern "C" void ResetSceneModeSettings(u8 *scene) {
  RequestSceneMode(*(void **)(scene + 16), 19);
  gPlayMaxLives = 0;
  gPlayTempo = 120;
  gPlayGame = 0;
  gPlayHighScores = 0;
  gPlayHighScoreCount = 0;
  gPlaySet = 0;
  gPlayRoundRule = 0;
  gPlayList = 0;
  gPlayListLength = 0;
  gPlayMode = 8;
  gEditLock = 4;
}
