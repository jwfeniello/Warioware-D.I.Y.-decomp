/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_StartIntro ov026_021e8c38_usa_Start
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlaySoundEffect target_02005ba4
#define ShowTvSet target_021ebcac
#define gScreens target_020c94f4
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
int IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(unsigned char *player, int sound);
void PlaySoundEffect(unsigned char *handle, int sound);
void ShowTvSet(TvStage *stage);
}

/* startIntro (slot 44): the bridge music and the sound of a television
 * switched on; the set as TvStage_PrepareSession builds it, with a dial per
 * life, without the score and the plate. TvStage_IsIntroDone goes on. */
extern "C" void TvStage_StartIntro(TvStage *stage) {
  if (stage->noIntro != 0)
    return;
  if (IsSaveFlag2ClearOrEditLocked() != 0) {
    switch (stage->series) {
    case TV_SERIES_DIY: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BRIDGE); break;
    case TV_SERIES_DIAMOND: PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_BRIDGE); break;
    case TV_SERIES_MIX: PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_BRIDGE); break;
    default: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_BRIDGE); break;
    }
    PlaySoundEffect(stage->sound, TV_SOUND_POWER_ON);
  }
  ((MicrogamePlayScene *)stage)->prepareSession();
  SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemStill[stage->style]);
  for (int i = 0; i < gPlayMaxLives; i++) {
    if (stage->showsDials != 0)
      SetControlVisibility(&stage->dials[i], 1);
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image, gTvDialFirst[stage->style]);
  }
  for (int i = 0; i < TV_SCORE_DIGITS; i++)
    SetControlVisibility(&stage->scoreDigits[i], 0);
  if (stage->series != TV_SERIES_NONE)
    SetControlVisibility(&stage->plate, 0);
  for (int side = 0; side < 2; side++) {
    StageSprite *speaker = &stage->speakers[side];
    SetSpriteAnimationIndex(speaker->image, gTvSpeakerFirst[stage->style]);
    SetControlVisibility(speaker, 1);
  }
  SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftStill[stage->style]);
  SetControlVisibility(&stage->mustache[0], 1);
  SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightStill[stage->style]);
  SetControlVisibility(&stage->mustache[1], 1);
  ShowTvSet(stage);
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG2;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG2;
}
