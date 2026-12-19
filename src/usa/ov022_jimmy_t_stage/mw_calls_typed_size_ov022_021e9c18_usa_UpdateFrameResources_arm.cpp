/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateCommand ov022_021e9c18_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTCommandSteps[];
}

/* Hook updateCommand: zooms in between Jimmy's legs, one frame a tick,
 * until the microgame fills the bottom screen. */
extern "C" void JimmyTStage_UpdateCommand(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  int bottom, top;
  for (int i = 0; i < 10; ++i) {
    if (tick <= gJimmyTCommandSteps[i].end) {
      bottom = gJimmyTCommandSteps[i].bottom;
      top = gJimmyTCommandSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
