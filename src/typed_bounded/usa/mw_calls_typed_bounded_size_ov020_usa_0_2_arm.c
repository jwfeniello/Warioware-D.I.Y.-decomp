/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowsRoundButtons ov020_021e4c80_usa_typed_bounded
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* True for the PLAY_MODE_SETS round sets where StartSceneRound shows the
 * round buttons: sets 5, 6, 14, 15, 18 and 19, and sets 9-13 when
 * gPlayRoundRule equals the set. */
int ShowsRoundButtons(MicrogamePlay *play)
{
  int result;

  if (gPlayMode != PLAY_MODE_SETS)
    return 0;
  switch (gPlaySet)
  {
    case 5:
    case 6:
    case 14:
    case 15:
    case 18:
    case 19:
      result = 1;
      break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
      result = gPlaySet == gPlayRoundRule;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
