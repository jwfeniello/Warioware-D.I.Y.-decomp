/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnLost ov025_021ec1dc_usa_SetAlternateSceneMotionSequence
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define GetPaletteIndexForTarget target_02007eb0
#define PushAnimationKeyframe target_0200d7bc
#define ShowNineVoltStreet target_021ef5d0
#define SetSpriteAnimationIfChanged target_0200aa6c
#define gPalettes target_021a0a6c
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                             int curve);
void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                           int curve, int flags, int sound);
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
int GetPaletteIndexForTarget(int target);
void ShowNineVoltStreet(NineVoltStage *stage);
void SetSpriteAnimationIfChanged(SpriteImage *image, int animation);
}

/* onLost (slot 59): 9-Volt lands on his board again, but the ground opens
 * (NineVoltStage_UpdateLostOutro) and he drops into the pit: first he and
 * the board, his eyes hanging in the air a moment longer. If a life is left
 * he is back, blinking, after 89 ticks. */
extern "C" void NineVoltStage_OnLost(NineVoltStage *stage) {
  gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
  gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_MAIN_BG)], gNineVoltStreetPalette, 0);
  LoadPaletteFromBuffer(&gPalettes[GetPaletteIndexForTarget(STAGE_SUB_BG)], gNineVoltStreetPalette, 0);
  gScreens[SCREEN_MAIN].bg1CharBase = 7;
  gScreens[SCREEN_SUB].bg1CharBase = 7;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_MAIN, 2) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 1) = 1;
  STAGE_BG_PRIORITY(SCREEN_SUB, 2) = 1;
  ShowNineVoltStreet(stage);
  SetControlVisibility(&stage->livesLabel, 1);
  SetControlVisibility(&stage->nameLabel, 1);
  SetControlVisibility(&stage->livesIcon, 1);
  SetControlVisibility(&stage->nineVolt, 1);
  SetControlVisibility(&stage->block, 1);
  SetControlVisibility(&stage->board, 1);
  SetControlVisibility(&stage->eyes, 1);
  for (int i = 0; i < NINE_VOLT_DIGITS; ++i) {
    SetControlVisibility(&stage->scoreDigits[i], 1);
  }
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  ClearMotion(&stage->nineVolt.motion);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_OLLIE,
                          118, 86, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(4), NINE_VOLT_ANIM_OLLIE, 118,
                          123, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(5), NINE_VOLT_ANIM_RIDE, 120,
                          125, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(29), NINE_VOLT_ANIM_RIDE, 120,
                          125, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(30), NINE_VOLT_ANIM_FALL, 121,
                          121, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(44), NINE_VOLT_ANIM_FALL, 121,
                          121, MOTION_CURVE_EASE_OUT);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(45), NINE_VOLT_ANIM_FALL, 121, 121,
                        MOTION_CURVE_EASE_IN_CUBIC, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_FALL);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(59), NINE_VOLT_ANIM_FALL, 121,
                          184, MOTION_CURVE_EASE_IN_CUBIC);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(88), NINE_VOLT_ANIM_FALL, 121,
                          184, MOTION_CURVE_EASE_IN_CUBIC);
  if (stage->play.lives) {
    PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(89), NINE_VOLT_ANIM_BACK, 120,
                            125, MOTION_CURVE_HOLD);
  }
  stage->nineVolt.motion.control.loop = 0;
  stage->board.x = 0;
  stage->board.y = 0;
  ClearMotion(&stage->board.motion);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, -32,
                          -32, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS(29), NINE_VOLT_ANIM_KEEP, -32, -32,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS(30), NINE_VOLT_ANIM_BOARD, 121, 121,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS(44), NINE_VOLT_ANIM_BOARD, 121, 121,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS(45), NINE_VOLT_ANIM_BOARD, 120, 125,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->board.motion, NINE_VOLT_TICKS(59), NINE_VOLT_ANIM_BOARD, 120, 188,
                          MOTION_CURVE_EASE_IN);
  stage->board.motion.control.loop = 0;
  stage->eyes.x = 0;
  stage->eyes.y = 0;
  ClearMotion(&stage->eyes.motion);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, -32,
                          -32, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS(29), NINE_VOLT_ANIM_KEEP, -32, -32,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS(30), NINE_VOLT_ANIM_EYES, 121, 121,
                          MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS(64), NINE_VOLT_ANIM_EYES, 121, 121,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS(65), NINE_VOLT_ANIM_EYES, 121, 121,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->eyes.motion, NINE_VOLT_TICKS(74), NINE_VOLT_ANIM_EYES, 121, 184,
                          MOTION_CURVE_EASE_IN);
  stage->eyes.motion.control.loop = 0;
  SetSpriteAnimationIfChanged(stage->block.image, NINE_VOLT_ANIM_BLOCK_USED);
}
