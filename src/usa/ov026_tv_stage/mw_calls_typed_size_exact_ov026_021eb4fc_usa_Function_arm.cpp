/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_IsSessionIntroDone ov026_021eb4fc_usa_Function
#define SetAnimationIfChanged target_0200aa6c
#define SetAnimationTotalDuration target_0200ac00
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
#define UpdateTvSignalIcon target_021ec804
#define GetTvTimelinePicture target_021ebc74
#define SetTvPicture target_021ec000
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
void SetTvPicture(TvStage *stage, int picture);
void SetAnimationIfChanged(SpriteImage *image, int animation);
void SetAnimationTotalDuration(SpriteImage *image);
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
}

/* sessionIntroDone (slot 75): the intro of TvStage_StartSessionIntro. The
 * set is held at the end of its droop for 35 ticks, then rises while the
 * television comes on and a dial appears every 10 ticks, one per life; from
 * tick 120 on it idles and the plate is shown. Done after 240 ticks. */
extern "C" int TvStage_IsSessionIntroDone(TvStage *stage, int time) {
  int tick;
  int i;
  int dials;
  int j;
  UpdateTvSignalIcon(stage);
  tick = time >> 12;
  SetTvPicture(stage, GetTvTimelinePicture(stage, tick, gTvPowerOnTimeline, 15, 12));
  if (tick >= 120) {
    SetAnimationIfChanged(stage->emblem.image, gTvEmblemIdle[stage->style]);
    for (i = 0; i < gPlayMaxLives; i++)
      SetAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                            (short)(gTvDialFirst[stage->style] + TV_DIAL_IDLE));
    if (stage->series != TV_SERIES_NONE)
      SetControlVisibility(&stage->plate, 1);
    SetAnimationIfChanged(stage->speakers[0].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_IDLE));
    SetAnimationIfChanged(stage->speakers[1].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_IDLE));
    SetAnimationIfChanged(stage->mustache[0].image, gTvMustacheLeftIdle[stage->style]);
    SetAnimationIfChanged(stage->mustache[1].image, gTvMustacheRightIdle[stage->style]);
  } else if (tick >= 35) {
    SetAnimationIfChanged(stage->emblem.image, gTvEmblemRise[stage->style]);
    SetAnimationIfChanged(stage->speakers[0].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_RISE));
    SetAnimationIfChanged(stage->speakers[1].image,
                          (short)(gTvSpeakerFirst[stage->style] + TV_SPEAKER_RISE));
    SetAnimationIfChanged(stage->mustache[0].image, gTvMustacheLeftRise[stage->style]);
    SetAnimationIfChanged(stage->mustache[1].image, gTvMustacheRightRise[stage->style]);
    dials = _s32_div_f(tick - 35, 10) + 1;
    if (dials > gPlayMaxLives)
      dials = gPlayMaxLives;
    for (j = 0; j < dials; j++) {
      StageSprite *dial = &STAGE_SPRITES(stage->dials)[j];
      SetAnimationIfChanged(dial->image, (short)(gTvDialFirst[stage->style] + TV_DIAL_APPEAR));
      if (stage->showsDials != 0)
        SetControlVisibility(dial, 1);
    }
  } else {
    SetAnimationTotalDuration(stage->emblem.image);
    SetAnimationTotalDuration(stage->speakers[0].image);
    SetAnimationTotalDuration(stage->speakers[1].image);
    SetAnimationTotalDuration(stage->mustache[0].image);
    SetAnimationTotalDuration(stage->mustache[1].image);
  }
  return tick >= TV_INTRO_TICKS;
}
