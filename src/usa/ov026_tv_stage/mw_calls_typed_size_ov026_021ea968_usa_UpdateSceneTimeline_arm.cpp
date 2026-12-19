/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateWonLifeOutro ov026_021ea968_usa_UpdateSceneTimeline
#define UpdateTvSignalIcon target_021ec804
#define GetTvTimelinePicture target_021ebc74
#define SetTvPicture target_021ec000
#define SlideTvMessageIn target_021ec6f0
#define SlideTvMessageOut target_021ec780
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
void SetTvPicture(TvStage *stage, int picture);
void SlideTvMessageIn(TvStage *stage, int animation), SlideTvMessageOut(TvStage *stage);
}

/* updateWonLifeOutro (slot 63): Wario grins on the television, then it goes
 * dark under the "1UP" message, which slides in after 15 ticks and leaves in
 * time for the end of the outro. */
extern "C" void TvStage_UpdateWonLifeOutro(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  int picture = GetTvTimelinePicture(stage, tick, gTvOneUpTimeline, 3, 2);
  SetTvPicture(stage, picture);
  if (stage->messageState == TV_MESSAGE_WAITING && tick >= 15)
    SlideTvMessageIn(stage, gTvMessageOneUp[stage->style]);
  if (stage->messageState == TV_MESSAGE_SHOWN && tick >= 105 - TV_MESSAGE_SLIDE_FRAMES(gPlayTempo))
    SlideTvMessageOut(stage);
}
