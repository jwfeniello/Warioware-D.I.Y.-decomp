/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateGameOver ov022_021ead30_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTGameOverSteps[];
}

/* Hook updateGameOver: Jimmy sinks to his knees in the dark and sobs,
 * probably (frames GOver1 and 2 alternate); he stands up again at 225. */
extern "C" void JimmyTStage_UpdateGameOver(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  int bottom, top;
  for (int i = 0; i < 21; ++i) {
    if (tick <= gJimmyTGameOverSteps[i].end) {
      bottom = gJimmyTGameOverSteps[i].bottom;
      top = gJimmyTGameOverSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
