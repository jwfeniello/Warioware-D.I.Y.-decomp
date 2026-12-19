/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdatePlay ov022_021e9cbc_usa_UpdateFrameResources
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTPlaySteps[];
}

/* Hook updatePlay: only the top screen moves, Jimmy's head bobbing every
 * 30 ticks; the bottom screen is the microgame. The time includes the 10
 * ticks of the command phase. */
extern "C" void JimmyTStage_UpdatePlay(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  tick -= PLAY_COMMAND_TICKS;
  int bottom, top; /* the last step covers the rest of the cycle, so they are always set */
  for (register int i = 0; i < 3; ++i) {
    if (tick % JIMMY_CYCLE_TICKS <= gJimmyTPlaySteps[i].end) {
      bottom = gJimmyTPlaySteps[i].bottom;
      top = gJimmyTPlaySteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
