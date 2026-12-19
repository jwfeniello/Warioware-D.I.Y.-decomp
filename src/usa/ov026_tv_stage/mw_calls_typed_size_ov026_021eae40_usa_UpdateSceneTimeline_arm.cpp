/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateBoss ov026_021eae40_usa_UpdateSceneTimeline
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

/* updateBoss (slot 67): as TvStage_UpdateSpeedUp with the "BOSS STAGE"
 * message. */
extern "C" void TvStage_UpdateBoss(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  int picture = GetTvTimelinePicture(stage, tick, gTvBossTimeline, 6, 5);
  SetTvPicture(stage, picture);
  if (stage->messageState == TV_MESSAGE_WAITING && tick >= 30)
    SlideTvMessageIn(stage, gTvMessageBoss[stage->style]);
  if (stage->messageState == TV_MESSAGE_SHOWN && tick >= PLAY_BOSS_TICKS - TV_MESSAGE_SLIDE_FRAMES(gPlayTempo))
    SlideTvMessageOut(stage);
}
