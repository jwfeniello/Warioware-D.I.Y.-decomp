/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TvStage_UpdateGameOver ov026_021eaf94_usa_UpdateSceneTimeline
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

/* updateGameOver (slot 71): beaten Wario is on the picture for 30 ticks,
 * then the television switches itself off (burst, line, dark). After 60 ticks
 * "GAME OVER" slides in. As gameOverSettled is set then, the later calls
 * return early and the message stays. */
extern "C" void TvStage_UpdateGameOver(TvStage *stage, int time) {
  UpdateTvSignalIcon(stage);
  int tick = time >> 12;
  if (stage->gameOverSettled)
    return;
  int picture = GetTvTimelinePicture(stage, tick, gTvGameOverTimeline, 6, 0);
  SetTvPicture(stage, picture);
  if (tick > 60)
    stage->gameOverSettled = 1;
  if (stage->messageState == TV_MESSAGE_WAITING && tick >= 60)
    SlideTvMessageIn(stage, gTvMessageGameOver[stage->style]);
  if (stage->messageState == TV_MESSAGE_SHOWN && tick >= 240 - TV_MESSAGE_SLIDE_FRAMES(gPlayTempo))
    SlideTvMessageOut(stage);
}
