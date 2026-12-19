/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_UpdateRoundStart ov025_021eac88_usa_UpdateTimedSceneScroll
#define PlaySoundEffect target_02005ba4
#define SetSoundPlayTempo target_021e42ec
#define InterpolateQuadraticOut target_0200c558
#define ScrollNineVoltStreet target_021ef944
#define PushNineVoltBlock target_021efc74
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
int InterpolateQuadraticOut(int time, int start, int end, int from, int to);
void PlaySoundEffect(unsigned char *handle, int sound);
void SetSoundPlayTempo(NineVoltStage *stage, unsigned char *handle),
    ScrollNineVoltStreet(NineVoltStage *stage, int scroll),
    PushNineVoltBlock(NineVoltStage *stage);
int GetDisplayObjectY(StageSprite *sprite);
}

/* The height at which 9-Volt's head touches the block. */
#define NINE_VOLT_HIT_Y 104

/* updateRoundStart (slot 48), every frame: from tick 11 to 45 the street
 * scrolls on to the next block (fast, then slowing down) with the sound of the
 * skateboard; the head's sound when the jump reaches the block. */
extern "C" void NineVoltStage_UpdateRoundStart(NineVoltStage *stage, int time) {
  int tick = time >> 12;
  if (tick >= 11 && tick <= 45) {
    stage->scroll = InterpolateQuadraticOut(tick, 11, 45, 0, NINE_VOLT_SCROLL_LENGTH << 12);
    if (!stage->skateSoundPlayed) {
      PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_SKATEBOARD);
      SetSoundPlayTempo(stage, stage->sound);
      stage->skateSoundPlayed = 1;
    }
  }
  if (stage->scroll > (NINE_VOLT_SCROLL_LENGTH << 12))
    stage->scroll = NINE_VOLT_SCROLL_LENGTH << 12;
  ScrollNineVoltStreet(stage, stage->scroll);
  PushNineVoltBlock(stage);
  if (!stage->headSoundPlayed && GetDisplayObjectY(&stage->nineVolt) <= NINE_VOLT_HIT_Y) {
    PlaySoundEffect(stage->sound, NINE_VOLT_SOUND_HEAD);
    SetSoundPlayTempo(stage, stage->sound);
    stage->headSoundPlayed = 1;
  }
}
