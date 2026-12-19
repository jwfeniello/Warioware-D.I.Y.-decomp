/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateWonOutro ov022_021ea32c_usa_UpdateFrameResources
#define SetControlVisibility target_0200ea20
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTWonSteps[];
void SetControlVisibility(StageSprite *, int);
}

/* Hook updateWonOutro: Jimmy swings a leg out and back, with sparkles on
 * both screens after tick 20. From 90 on it hides the 1-Up afro unless a
 * bald 1-Up frame is shown; this function's own table has none. */
extern "C" void JimmyTStage_UpdateWonOutro(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  if (tick > 20) {
    for (int j = 0; j < JIMMY_SPARKLES; ++j)
      SetControlVisibility(&stage->sparkles[j], 1);
  }
  int bottom, top;
  for (int i = 0; i < 10; ++i) {
    if (tick <= gJimmyTWonSteps[i].end) {
      bottom = gJimmyTWonSteps[i].bottom;
      top = gJimmyTWonSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
  if (tick >= 90 && top != JIMMY_1UP_TOP + 1 && top != JIMMY_1UP_TOP + 2)
    SetControlVisibility(&stage->hair, 0);
}
