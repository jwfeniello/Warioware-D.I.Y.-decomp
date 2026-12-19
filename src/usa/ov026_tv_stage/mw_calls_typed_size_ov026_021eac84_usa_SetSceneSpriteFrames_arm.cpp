/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnBoss ov026_021eac84_usa_SetSceneSpriteFrames
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define ShowTvSet target_021ebcac
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
int IsSaveFlag2ClearOrEditLocked();
void PlaySoundIfEnabled(unsigned char *player, int sound);
void ShowTvSet(TvStage *stage);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
}

/* onBoss (slot 66): the boss jingle and the dancing set, as
 * TvStage_OnSpeedUp. TvStage_UpdateBoss brings the "BOSS STAGE" message. */
extern "C" void TvStage_OnBoss(TvStage *stage) {
  if (IsSaveFlag2ClearOrEditLocked()) {
    switch (stage->series) {
    case TV_SERIES_DIY:
      PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BOSS);
      break;
    case TV_SERIES_DIAMOND:
      PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_BOSS);
      break;
    case TV_SERIES_MIX:
      PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_BOSS);
      break;
    default:
      PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BOSS);
      break;
    }
  }
  ShowTvSet(stage);
  for (int i = 0; i < stage->play.lives; i++)
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image,
                            (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
  SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemBounce[stage->style]);
  SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftCheer[stage->style]);
  SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightCheer[stage->style]);
  for (int i = 0; i < 2; ++i)
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->speakers)[i].image,
                            (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_BOUNCE));
  stage->messageState = TV_MESSAGE_WAITING;
}
