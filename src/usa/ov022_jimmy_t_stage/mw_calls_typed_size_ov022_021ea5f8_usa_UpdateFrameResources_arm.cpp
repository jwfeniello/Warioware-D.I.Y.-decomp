/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateSpeedUp ov022_021ea5f8_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTSpeedUpSteps[];
}

/* Hook updateSpeedUp: Jimmy runs on the spot, two strides every 30 ticks. */
extern "C" void JimmyTStage_UpdateSpeedUp(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  tick %= JIMMY_CYCLE_TICKS;
  int bottom, top; /* the last step covers the rest of the cycle, so they are always set */
  for (int i = 0; i < 4; ++i) {
    if (tick <= gJimmyTSpeedUpSteps[i].end) {
      bottom = gJimmyTSpeedUpSteps[i].bottom;
      top = gJimmyTSpeedUpSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
