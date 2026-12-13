/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsPlaySessionOver ov020_021e4fc8_usa_ShouldFinishRound
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* Games a PLAY_MODE_THREE session plays. */
#define THREE_GAMES 3

/* Whether the session ends after this round: always without a scene;
 * PLAY_MODE_THREE after three games, PLAY_MODE_UNTIL_WON once a game is
 * won, the one-game modes (1, 7, 8, 11) at once, PLAY_MODE_SETS_TO_BOSS at
 * 0 lives or after the boss game, and the other modes at 0 lives when
 * lives are counted (gPlayMaxLives). */
extern "C" int IsPlaySessionOver(PlayRoundList *list) {
  MicrogamePlay *play = list->scene;
  if (!play)
    return 1;
  switch (gPlayMode) {
  case PLAY_MODE_THREE:
    if (play->gamesPlayed == THREE_GAMES)
      return 1;
    break;
  case PLAY_MODE_UNTIL_WON:
    if (play->runtime.won)
      return 1;
    break;
  case PLAY_MODE_SINGLE:
  case PLAY_MODE_7:
  case PLAY_MODE_SLOT_8:
  case PLAY_MODE_11:
    return 1;
  case PLAY_MODE_SETS_TO_BOSS:
    if (!play->lives || list->boss)
      return 1;
    break;
  default:
    if (gPlayMaxLives && !play->lives)
      return 1;
    break;
  }
  return 0;
}
