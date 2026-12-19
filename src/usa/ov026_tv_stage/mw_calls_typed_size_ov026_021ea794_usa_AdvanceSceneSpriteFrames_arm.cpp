/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateLostOutro ov026_021ea794_usa_AdvanceSceneSpriteFrames
#define SetAnimationIfChanged target_0200aa6c
#define SetTvPicture target_021ec000
#define IsSceneVariantSoundEnabled target_021e428c
#define UpdateTvSignalIcon target_021ec804
#define GetTvTimelinePicture target_021ebc74
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetAnimationIfChanged(SpriteImage *image, short animation);
int IsSceneVariantSoundEnabled();
void SetTvPicture(TvStage *stage, int picture);
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
}

/* updateLostOutro (slot 62): after 15 ticks the dial of the life just lost
 * vanishes (play.lives already counts without it) and the set droops, with
 * Wario beaten on the television. A sample whose result does not count just
 * shows Wario's face. */
extern "C" void TvStage_UpdateLostOutro(TvStage *stage, int time) {
  if (!IsSceneVariantSoundEnabled()) {
    SetTvPicture(stage, TV_PICTURE_FACE);
    if ((time >> 12) > 30) {
      for (int i = 0; i < stage->play.lives; i++)
        SetAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                              (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
    }
    return;
  }
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  SetTvPicture(stage, GetTvTimelinePicture(stage, tick, gTvLostTimeline, 5, 3));
  if (tick <= 15)
    return;
  SetAnimationIfChanged(STAGE_SPRITES(stage->dials)[stage->play.lives].image,
                        (short)(gTvDialFirst[stage->style] + TV_DIAL_VANISH));
  SetAnimationIfChanged(stage->emblem.image, gTvEmblemDroop[stage->style]);
  SetAnimationIfChanged(stage->mustache[0].image, gTvMustacheLeftDroop[stage->style]);
  SetAnimationIfChanged(stage->mustache[1].image, gTvMustacheRightDroop[stage->style]);
  for (int i = 0; i < 2; ++i)
    SetAnimationIfChanged(STAGE_SPRITES(stage->speakers)[i].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_DROOP));
}
