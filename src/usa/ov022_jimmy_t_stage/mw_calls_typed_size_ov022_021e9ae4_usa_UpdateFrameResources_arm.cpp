/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateRoundStart ov022_021e9ae4_usa_UpdateFrameResources
#define JimmyTStage_SetScoreDigits target_021eb0ec
#define JimmyTStage_ShowBottomFrame target_021eb180
#define JimmyTStage_ShowTopFrame target_021eb1f8
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTRoundStartLeftSteps[];
extern JimmyTStep gJimmyTRoundStartRightSteps[];
void JimmyTStage_SetScoreDigits(JimmyTStage *, int);
}

/* Hook updateRoundStart: Jimmy steps twice and leans to the left or the
 * right, by turns every round. The new score appears after tick 15. */
extern "C" void JimmyTStage_UpdateRoundStart(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  if (tick > 15) {
    int score = stage->play.gamesPlayed;
    if (score > PLAY_SHOWN_SCORE_MAX)
      score = PLAY_SHOWN_SCORE_MAX;
    JimmyTStage_SetScoreDigits(stage, score);
  }
  int bottom, top;
  if (stage->leanLeft) {
    for (int i = 0; i < 12; ++i) {
      if (tick <= gJimmyTRoundStartLeftSteps[i].end) {
        bottom = gJimmyTRoundStartLeftSteps[i].bottom;
        top = gJimmyTRoundStartLeftSteps[i].top;
        break;
      }
    }
  } else {
    for (int i = 0; i < 12; ++i) {
      if (tick <= gJimmyTRoundStartRightSteps[i].end) {
        bottom = gJimmyTRoundStartRightSteps[i].bottom;
        top = gJimmyTRoundStartRightSteps[i].top;
        break;
      }
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  JimmyTStage_ShowTopFrame(stage, top, 1, 0);
}
