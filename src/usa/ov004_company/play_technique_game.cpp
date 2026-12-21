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
