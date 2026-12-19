/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateGameOver ov024_021ee408_usa_UpdateSceneSpritePositions
#define CubicInterpolate target_0200c51c
#define SetControlVisibility target_0200ea20
#define SetOrbulonLoosePartY target_021ef748
#define StartInterpolationReversed target_0200c558
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonSubBg2 target_021ef2e0
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

// Every frame of the game over screen: the last stage with Orbulon hangs in
// the air until tick 35, then falls through both screens. "GameOver" comes
// up from below (90-120) and sinks again (from 201). No smoke.
extern "C" void OrbulonStage_UpdateGameOver(OrbulonStage *stage, int time) {
  int ticks = STAGE_TICKS(time);
  if (ticks > 200)
    stage->caption.y = CubicInterpolate(ticks, 200, 230, 96, 288);
  else if (ticks >= 90 && ticks <= 120) {
    stage->caption.y = StartInterpolationReversed(ticks, 90, 120, 288, 96);
    SetControlVisibility(&stage->caption, 1);
  }
  if (ticks > 35) {
    stage->loosePartY = CubicInterpolate(ticks, 36, 60, ORBULON_PIXELS(110), ORBULON_PIXELS(480));
    SetOrbulonLoosePartY(stage, stage->loosePartY >> 12);
    if (stage->loosePartY > ORBULON_PIXELS(480))
      for (int i = 0; i < 2; i++)
        SetControlVisibility(&stage->loosePart[i], 0);
  } else if (ticks > 10) {
    stage->loosePartY = ORBULON_PIXELS(110);
    SetOrbulonLoosePartY(stage, stage->loosePartY >> 12);
  }
  SetOrbulonMainBg1(stage, ORBULON_NO_PICTURE);
  SetOrbulonMainBg2(stage, ORBULON_MAIN_SKY);
  SetOrbulonSubBg1(stage, ORBULON_NO_PICTURE);
  SetOrbulonSubBg2(stage, ORBULON_SUB_SKY);
}
