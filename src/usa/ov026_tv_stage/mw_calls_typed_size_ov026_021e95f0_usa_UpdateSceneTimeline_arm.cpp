/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateRoundStart ov026_021e95f0_usa_UpdateSceneTimeline
#define UpdateTvSignalIcon target_021ec804
#define GetTvTimelinePicture target_021ebc74
#define SetTvPicture target_021ec000
#define SetSpriteAnimationIfChanged target_0200aa6c
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
void SetTvPicture(TvStage *stage, int picture);
void SetSpriteAnimationIfChanged(SpriteImage *image, short animation);
}

/* updateRoundStart (slot 48), every frame: the picture flickers (two frames
 * of static in turn for 20 ticks), then shows Wario's face; after 30 ticks the
 * dials stop turning and idle. */
extern "C" void TvStage_UpdateRoundStart(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  int picture = GetTvTimelinePicture(stage, tick, gTvRoundStartTimeline, 5, 4);
  SetTvPicture(stage, picture);
  if (tick > 30)
    for (int i = 0; i < stage->play.lives; ++i)
      SetSpriteAnimationIfChanged(STAGE_SPRITES(stage->dials)[i].image,
                            (short)(TV_DIAL_IDLE + gTvDialFirst[stage->style]));
}
