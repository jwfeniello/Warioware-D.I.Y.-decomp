/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateBoss ov022_021ea6bc_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTBossSteps[];
}

/* Hook updateBoss: Jimmy bounces at the knees in reddish light, one bounce
 * every 30 ticks. */
extern "C" void JimmyTStage_UpdateBoss(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  tick %= JIMMY_CYCLE_TICKS;
  int bottom, top; /* the last step covers the rest of the cycle, so they are always set */
  for (int i = 0; i < 3; ++i) {
    if (tick <= gJimmyTBossSteps[i].end) {
      bottom = gJimmyTBossSteps[i].bottom;
      top = gJimmyTBossSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
