/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateScoreScreen ov022_021eada8_usa_UpdateFrameResources
#define PlaySoundIfEnabled target_02005b84
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTScoreScreenSteps[];
void PlaySoundIfEnabled(u8 *, int);
}

/* Hook updateScoreScreen: Jimmy stands in the dark behind the score panel,
 * alternating two frames every 15 ticks. */
extern "C" void JimmyTStage_UpdateScoreScreen(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  if (tick == 1)
    PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_SCORE_SCREEN);
  int bottom, top; /* the last step covers the rest of the cycle, so they are always set */
  for (register int i = 0; i < 2; ++i) {
    if (tick % JIMMY_CYCLE_TICKS < gJimmyTScoreScreenSteps[i].end) {
      bottom = gJimmyTScoreScreenSteps[i].bottom;
      top = gJimmyTScoreScreenSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
