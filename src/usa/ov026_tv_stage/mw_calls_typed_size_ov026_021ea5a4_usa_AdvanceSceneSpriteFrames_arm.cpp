/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateWonOutro ov026_021ea5a4_usa_AdvanceSceneSpriteFrames
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetTvPicture target_021ec000
#define IsSceneVariantSoundEnabled target_021e428c
#define UpdateTvSignalIcon target_021ec804
#define GetTvTimelinePicture target_021ebc74
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetSpriteAnimationIfChanged(SpriteImage *image, short animation);
int IsSceneVariantSoundEnabled();
void SetTvPicture(TvStage *stage, int picture);
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
}

/* updateWonOutro (slot 61): after 15 ticks Wario grins on the television
 * and the set cheers: emblem bouncing, moustache and speakers up, dials
 * idling. A sample whose result does not count just shows Wario's face. */
extern "C" void TvStage_UpdateWonOutro(TvStage *stage, int time) {
  if (!IsSceneVariantSoundEnabled()) {
    SetTvPicture(stage, TV_PICTURE_FACE);
    if ((time >> 12) > 30) {
      for (int i = 0; i < stage->play.lives; i++)
        SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                              (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
    }
    return;
  }
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  SetTvPicture(stage, GetTvTimelinePicture(stage, tick, gTvWonTimeline, 5, 1));
  if (tick <= 15)
    return;
  for (int i = 0; i < stage->play.lives; i++)
    SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                          (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
  SetSpriteAnimationIfChanged(stage->emblem.image, gTvEmblemBounce[stage->style]);
  SetSpriteAnimationIfChanged(stage->mustache[0].image, gTvMustacheLeftCheer[stage->style]);
  SetSpriteAnimationIfChanged(stage->mustache[1].image, gTvMustacheRightCheer[stage->style]);
  for (int i = 0; i < 2; ++i)
    SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->speakers)[i].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_CHEER));
}
