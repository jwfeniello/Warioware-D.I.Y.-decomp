/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_IsSessionIntroDone ov022_021eaf94_usa_UpdateFrameResources
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define JimmyTStage_ShowTopFrame target_021eb1f8
#define JimmyTStage_ShowBottomFrame target_021eb180
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTSessionIntroSteps[];
void SetSpriteAnimationIfChanged(SpriteImage *, int), SetControlVisibility(StageSprite *, int);
}

/* Hook sessionIntroDone: the intro of a session without the opening film
 * (a retry). Jimmy stands still while the four life notes appear one by
 * one, from the last to the first, then dances to both sides; done after
 * 240 ticks. */
extern "C" int JimmyTStage_IsSessionIntroDone(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  int bottom = 0, top = 0;
  for (int i = 0; i < 9; ++i) {
    if (tick <= gJimmyTSessionIntroSteps[i].end) {
      bottom = gJimmyTSessionIntroSteps[i].bottom;
      top = gJimmyTSessionIntroSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  if (tick <= 120) {
    JimmyTStage_ShowTopFrame(stage, top, 0, 1);
    if (tick > 0) {
      SetSpriteAnimationIfChanged(&stage->lifeNotes[3].image, JIMMY_SEQUENCE_NOTE_APPEARS);
      SetControlVisibility(&stage->lifeNotes[3], 1);
    }
    if (tick > 30) {
      SetSpriteAnimationIfChanged(&stage->lifeNotes[2].image, JIMMY_SEQUENCE_NOTE_APPEARS);
      SetControlVisibility(&stage->lifeNotes[2], 1);
    }
    if (tick > 60) {
      SetSpriteAnimationIfChanged(&stage->lifeNotes[1].image, JIMMY_SEQUENCE_NOTE_APPEARS);
      SetControlVisibility(&stage->lifeNotes[1], 1);
    }
    if (tick > 90) {
      SetSpriteAnimationIfChanged(&stage->lifeNotes[0].image, JIMMY_SEQUENCE_NOTE_APPEARS);
      SetControlVisibility(&stage->lifeNotes[0], 1);
    }
  } else
    JimmyTStage_ShowTopFrame(stage, top, 1, 1);
  return tick >= 240;
}
