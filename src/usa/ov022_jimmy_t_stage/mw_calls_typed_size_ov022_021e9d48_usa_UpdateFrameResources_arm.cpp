/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateResult ov022_021e9d48_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTResultSteps[];
}

/* Hook updateResult: zooms back out from between Jimmy's legs, so the
 * microgame shrinks away; the zoom of updateCommand backwards. */
extern "C" void JimmyTStage_UpdateResult(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  int bottom, top;
  for (int i = 0; i < 10; ++i) {
    if (tick <= gJimmyTResultSteps[i].end) {
      bottom = gJimmyTResultSteps[i].bottom;
      top = gJimmyTResultSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
