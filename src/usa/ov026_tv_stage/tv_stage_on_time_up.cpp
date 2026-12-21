#include "wwdiy/tv_stage.h"

extern "C" {
int IsSaveFlag2ClearOrEditLocked(), IsPlayedGameWon(TvStage *stage),
    IsSceneVariantSoundEnabled(TvStage *stage);
void PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onTimeUp (slot 54): the jingle of the result, won or lost, of the series'
 * music. A sample whose result does not count always sounds won. */
extern "C" void TvStage_OnTimeUp(TvStage *stage) {
  if (!IsSaveFlag2ClearOrEditLocked())
    return;
  int won = IsPlayedGameWon(stage);
  if (!IsSceneVariantSoundEnabled(stage))
    won = 1;
  switch (stage->series) {
  case TV_SERIES_DIY:
    PlaySoundIfEnabled(stage->play.music, won ? TV_MUSIC1_OK : TV_MUSIC1_NG);
    break;
  case TV_SERIES_DIAMOND:
    PlaySoundIfEnabled(stage->play.music, won ? TV_MUSIC2_OK : TV_MUSIC2_NG);
    break;
  case TV_SERIES_MIX:
    PlaySoundIfEnabled(stage->play.music, won ? TV_MUSIC3_OK : TV_MUSIC3_NG);
    break;
  default:
    PlaySoundIfEnabled(stage->play.music, won ? TV_MUSIC1_OK : TV_MUSIC1_NG);
    break;
  }
}
