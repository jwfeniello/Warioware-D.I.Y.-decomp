#include "wwdiy/tv_stage.h"

extern "C" {
void SetTvPicture(TvStage *stage, int picture);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
void SetSpriteAnimationIfChanged(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
}

/* introDone (slot 45): a tick of the intro. The television is switched on
 * (gTvPowerOnTimeline); halfway the set comes to life: emblem, moustache,
 * speakers and dials start to idle and the plate with the series appears.
 * Done after 240 ticks, or at once in the modes without an intro. */
extern "C" int TvStage_IsIntroDone(TvStage *stage, int time) {
  if (stage->noIntro)
    return 1;
  int tick = time >> 12;
  SetTvPicture(stage, GetTvTimelinePicture(stage, tick, gTvPowerOnTimeline, 15, 12));
  if (tick > 120) {
    SetSpriteAnimationIfChanged(stage->emblem.image, gTvEmblemIdle[stage->style]);
    for (int i = 0; i < gPlayMaxLives; i++)
      SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                            (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
    if (stage->series != TV_SERIES_NONE)
      SetControlVisibility(&stage->plate, 1);
    for (int i = 0; i < 2; ++i)
      SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->speakers)[i].image,
                            (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_IDLE));
    SetSpriteAnimationIfChanged(stage->mustache[0].image, gTvMustacheLeftIdle[stage->style]);
    SetSpriteAnimationIfChanged(stage->mustache[1].image, gTvMustacheRightIdle[stage->style]);
  }
  return tick >= TV_INTRO_TICKS;
}
