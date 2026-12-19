/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateLostOutro ov022_021ea404_usa_UpdateFrameResources
#define SetControlVisibility target_0200ea20
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTLostSteps[];
void SetControlVisibility(StageSprite *, int);
}

/* Hook updateLostOutro: the lights go out, Jimmy bends down until he looks
 * at the player upside down between his legs, shaking, and comes up again.
 * The lost life's note is hidden after tick 38. */
extern "C" void JimmyTStage_UpdateLostOutro(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  if (tick > 38)
    SetControlVisibility(&stage->lifeNotes[stage->play.lives], 0);
  int bottom, top;
  for (int i = 0; i < 13; ++i) {
    if (tick <= gJimmyTLostSteps[i].end) {
      bottom = gJimmyTLostSteps[i].bottom;
      top = gJimmyTLostSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
