/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayTechniqueGame ov004_021e9df0_usa_ResetSceneModeSettings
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
#include "wwdiy/company.h"
extern "C" {
extern int gPlayTempo, gPlayMode, gPlayMaxLives, gPlayGame,
    gPlayHighScores, gPlayHighScoreCount, gPlaySet, gPlayRoundRule,
    gPlayList, gPlayListLength, gEditLock;
void RequestSceneMode(void *, int);
}

#define PLAY_TEMPO 120

/* Plays the technique's game (problemSprites[7], COMPANY_CALLBACK_PLAY_TECHNIQUE):
 * requests microgame play (scene mode 19) in play mode 8, which loads the
 * game of save group 8 at SaveManagerHigh.unknown28b54 (the technique),
 * with the other play settings cleared and the tempo at 120. */
extern "C" void PlayTechniqueGame(CompanyScene *scene) {
  RequestSceneMode(scene->base.manager, COMPANY_SCENE_PLAY);
  gPlayMaxLives = 0;
  gPlayTempo = PLAY_TEMPO;
  gPlayGame = 0;
  gPlayHighScores = 0;
  gPlayHighScoreCount = 0;
  gPlaySet = 0;
  gPlayRoundRule = 0;
  gPlayList = 0;
  gPlayListLength = 0;
  gPlayMode = COMPANY_PLAY_MODE_TECHNIQUE;
  gEditLock = COMPANY_EDIT_LESSON;
}
