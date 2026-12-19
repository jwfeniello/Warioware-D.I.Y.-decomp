/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_UpdateWonLifeOutro ov022_021ea4a4_usa_UpdateFrameResources
#define SetSpriteAnimationIfChanged target_0200aa6c
#define JimmyTStage_ShowTopFrame target_021eb1f8
#define JimmyTStage_ShowBottomFrame target_021eb180
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern "C" {
extern JimmyTStep gJimmyTWonLifeSteps[];
void SetSpriteAnimationIfChanged(SpriteImage *, int);
}

/* Hook updateWonLifeOutro: Jimmy is bald for a moment while the afro comes
 * down (OnWonLife moves it); the note of the life won back appears, and
 * from tick 46 on it is a plain note with the others. */
extern "C" void JimmyTStage_UpdateWonLifeOutro(JimmyTStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  int bottom, top;
  for (int i = 0; i < 6; ++i) {
    if (tick <= gJimmyTWonLifeSteps[i].end) {
      bottom = gJimmyTWonLifeSteps[i].bottom;
      top = gJimmyTWonLifeSteps[i].top;
      break;
    }
  }
  JimmyTStage_ShowBottomFrame(stage, bottom);
  if (tick > 45) {
    StageSprite *note = &stage->lifeNotes[stage->play.lives];
    SetSpriteAnimationIfChanged(&note->image, JIMMY_SEQUENCE_NOTE);
    JimmyTStage_ShowTopFrame(stage, top, 0, 1);
  } else if (tick > 15) {
    StageSprite *note = &stage->lifeNotes[stage->play.lives];
    SetSpriteAnimationIfChanged(&note->image, JIMMY_SEQUENCE_NOTE_APPEARS);
    JimmyTStage_ShowTopFrame(stage, top, 0, 0);
  } else
    JimmyTStage_ShowTopFrame(stage, top, 0, 0);
}
