#include "wwdiy/tv_stage.h"

extern "C" {
void UpdateTvSignalIcon(TvStage *stage);
int GetTvTimelinePicture(TvStage *stage, int tick, TvTimelineStep *steps, int count, int loopFrom);
void SetTvPicture(TvStage *stage, int picture);
void SlideTvMessageIn(TvStage *stage, int animation), SlideTvMessageOut(TvStage *stage);
}

/* updateSpeedUp (slot 65): the picture is disturbed, then dark, and "SPEED
 * UP" slides in from the right after 30 ticks; it leaves to the left so that
 * it is gone when the phase ends. */
extern "C" void TvStage_UpdateSpeedUp(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  int picture = GetTvTimelinePicture(stage, tick, gTvSpeedUpTimeline, 6, 5);
  SetTvPicture(stage, picture);
  if (stage->messageState == TV_MESSAGE_WAITING && tick >= 30)
    SlideTvMessageIn(stage, gTvMessageSpeedUp[stage->style]);
  if (stage->messageState == TV_MESSAGE_SHOWN && tick >= PLAY_SPEED_UP_TICKS - TV_MESSAGE_SLIDE_FRAMES(gPlayTempo))
    SlideTvMessageOut(stage);
}
