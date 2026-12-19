/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnWonLife ov025_021ec908_usa_StartSceneSpriteTracks
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define GetPaletteIndexForTarget target_02007eb0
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
void LoadPaletteFromBuffer(PaletteBuffer *palette, unsigned char *data, int);
int GetPaletteIndexForTarget(int target);
void ShowNineVoltStreet(NineVoltStage *stage);
void SetSpriteAnimationIfChanged(SpriteImage *image, int animation);
}

/* onWonLife (slot 60): a boss game won that gives a life back. A peach
 * comes along the street; after 60 ticks 9-Volt eats it. "1UP" crosses the
 * bottom screen; NineVoltStage_UpdateWonLifeOutro counts the life. */
extern "C" void NineVoltStage_OnWonLife(NineVoltStage *stage) {
  int i;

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
  SetControlVisibility(&stage->coinMain, 0);
  SetControlVisibility(&stage->coinSub, 0);
  SetControlVisibility(&stage->board, 0);
  SetControlVisibility(&stage->eyes, 0);
  i = 0;
  do {
    SetControlVisibility(&stage->scoreDigits[i], 1);
    i += 1;
  } while (i < NINE_VOLT_DIGITS);
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  ClearMotion(&stage->nineVolt.motion);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_OLLIE,
                          118, 86, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(4), NINE_VOLT_ANIM_OLLIE,
                          118, 123, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(5), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(59), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(60),
                          NINE_VOLT_ANIM_EAT_PEACH, 120, 125, MOTION_CURVE_HOLD);
  stage->nineVolt.motion.control.loop = 0;
  SetControlVisibility(&stage->powerUp, 1);
  stage->powerUp.x = 0;
  stage->powerUp.y = 0;
  ClearMotion(&stage->powerUp.motion);
  PushShownMotionKeyframe(&stage->powerUp.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_PEACH,
                          270, 130, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->powerUp.motion, NINE_VOLT_TICKS_CALL(59), NINE_VOLT_ANIM_PEACH,
                          147, 130, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->powerUp.motion, NINE_VOLT_TICKS_CALL(60), NINE_VOLT_ANIM_KEEP,
                          -32, -32, MOTION_CURVE_LINEAR);
  stage->powerUp.motion.control.loop = 0;
  SetControlVisibility(&stage->message, 0);
  stage->message.x = 0;
  stage->message.y = 0;
  ClearMotion(&stage->message.motion);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, 336,
                          46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(5), NINE_VOLT_ANIM_ONE_UP,
                          336, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(14), NINE_VOLT_ANIM_ONE_UP,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(95), NINE_VOLT_ANIM_ONE_UP,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(104), NINE_VOLT_ANIM_ONE_UP,
                          -80, 46, MOTION_CURVE_LINEAR);
  stage->message.motion.control.loop = 0;
  SetSpriteAnimationIfChanged(stage->block.image, NINE_VOLT_ANIM_BLOCK_USED);
  stage->itemSoundPlayed = 0;
}
