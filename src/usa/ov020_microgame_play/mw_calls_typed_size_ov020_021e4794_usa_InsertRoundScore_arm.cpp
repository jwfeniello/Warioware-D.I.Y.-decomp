/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InsertPlayHighScore ov020_021e4794_usa_InsertRoundScore
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
extern "C" SaveManagerHigh gSaveManagerHigh;

/* The session's score as shown and saved: gamesPlayed, at most 999. */
#define SHOWN_SCORE(play) \
  ((play)->gamesPlayed > PLAY_SHOWN_SCORE_MAX ? PLAY_SHOWN_SCORE_MAX : (play)->gamesPlayed)

/* Inserts the session's score into the high scores (gPlayHighScores, best
 * first) when it beats one of them: the lower ones move down, and
 * newHighScore and the save's dirty byte are set. Does nothing without a
 * high score table. */
extern "C" void InsertPlayHighScore(MicrogamePlay *play) {
  if (!gPlayHighScores)
    return;
  for (int i = 0; i < gPlayHighScoreCount; ++i) {
    if (SHOWN_SCORE(play) > gPlayHighScores[i]) {
      play->newHighScore = 1;
      for (int j = gPlayHighScoreCount - 1; j > i; --j)
        gPlayHighScores[j] = gPlayHighScores[j - 1];
      gPlayHighScores[i] = SHOWN_SCORE(play);
      gSaveManagerHigh.dirty = 1;
      return;
    }
  }
}
