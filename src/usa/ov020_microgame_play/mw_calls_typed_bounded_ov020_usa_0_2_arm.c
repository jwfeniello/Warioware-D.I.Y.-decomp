/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasLevelUps ov020_021e4d1c_usa_typed_bounded
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* True in PLAY_MODE_SETS with gPlayRoundRule 0-4: the sessions where the
 * end of a boss game leads to the level-up screen (FinishTimedSceneRound). */
int HasLevelUps(MicrogamePlay *play)
{
  int result;

  if (gPlayMode != PLAY_MODE_SETS)
    return 0;
  switch (gPlayRoundRule)
  {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      result = 1;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
