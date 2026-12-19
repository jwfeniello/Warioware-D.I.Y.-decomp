/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_OnRoundStart ov026_021e9328_usa_Function
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetTvSpriteTempo target_021ec7dc
#define PlaySoundIfEnabled target_02005b84
#define StopSoundEffect target_02005bb0
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define ShowTvSet target_021ebcac
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
void SetTvSpriteTempo(TvStage *stage, SpriteImage *image);
void StopSoundEffect(unsigned char *player, int fadeFrames);
void PlaySoundIfEnabled(unsigned char *player, int sound);
int IsSaveFlag2ClearOrEditLocked(void);
void ShowTvSet(TvStage *stage);
}

/* onRoundStart (slot 47): the "next game" music, and the set bounces in
 * time with it (the sprites' animations run at the session's tempo): the dials
 * of the lives turn, emblem, moustache and speakers bounce. The intro's
 * switching-on sound is stopped. */
extern "C" void TvStage_OnRoundStart(TvStage *stage) {
  int i;

  for (i = 0; i < TV_DIALS; i++) {
    StageSprite *dial = &stage->dials[i];
    SetTvSpriteTempo(stage, dial->image);
    SetControlVisibility(dial, 0);
  }
  for (i = 0; i < stage->play.lives; i++) {
    if (stage->showsDials != 0)
      SetControlVisibility(&STAGE_SPRITES(stage->dials)[i], 1);
    SetSpriteAnimationIndex(STAGE_SPRITES(stage->dials)[i].image,
                            (short)(gTvDialFirst[stage->style] + TV_DIAL_TURN));
  }
  SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemBounce[stage->style]);
  SetControlVisibility(&stage->emblem, 1);
  SetTvSpriteTempo(stage, stage->emblem.image);
  SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheLeftBounce[stage->style]);
  SetControlVisibility(&stage->mustache[0], 1);
  SetTvSpriteTempo(stage, stage->mustache[0].image);
  SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightBounce[stage->style]);
  SetControlVisibility(&stage->mustache[1], 1);
  SetTvSpriteTempo(stage, stage->mustache[1].image);
  for (int side = 0; side < 2; side++) {
    StageSprite *speaker = &stage->speakers[side];
    SetSpriteAnimationIndex(speaker->image,
                            (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_BOUNCE));
    SetControlVisibility(speaker, 1);
    SetTvSpriteTempo(stage, speaker->image);
  }
  StopSoundEffect(stage->play.music, 1);
  if (IsSaveFlag2ClearOrEditLocked() != 0) {
    switch (stage->series) {
    case TV_SERIES_DIY: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_NEXT); break;
    case TV_SERIES_DIAMOND: PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_NEXT); break;
    case TV_SERIES_MIX: PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_NEXT); break;
    default: PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_NEXT); break;
    }
  }
  ShowTvSet(stage);
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  StopSoundEffect(stage->sound, 0);
}
