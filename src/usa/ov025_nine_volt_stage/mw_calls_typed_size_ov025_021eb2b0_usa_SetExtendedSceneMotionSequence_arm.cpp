/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnWon ov025_021eb2b0_usa_SetExtendedSceneMotionSequence
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define PushAnimationKeyframe target_0200d7bc
#define ClearMotion target_0200d814
#define gScreens target_020c94f4
#define LoadPaletteFromBuffer target_02007b0c
#define GetPaletteIndexForTarget target_02007eb0
#define ShowNineVoltStreet target_021ef5d0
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
}

/* onWon (slot 58): the microgame is over and 9-Volt is back under his "?"
 * block. He hits it three more times, beaming, and each time a coin flies out
 * of it up to the top screen and falls back. Both screens have a coin sprite;
 * the top one's path is the bottom one's 192 lines further up. */
extern "C" void NineVoltStage_OnWon(NineVoltStage *stage) {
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
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(5), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 123, MOTION_CURVE_EASE_OUT);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(10), NINE_VOLT_ANIM_OLLIE_WON, 118,
                        123, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(14), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(20), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(24), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 123, MOTION_CURVE_EASE_IN);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(40), NINE_VOLT_ANIM_OLLIE_WON, 118,
                        123, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(44), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(50), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(54), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 123, MOTION_CURVE_EASE_IN);
  PushAnimationKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(70), NINE_VOLT_ANIM_OLLIE_WON, 118,
                        123, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_JUMP);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(74), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(80), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 86, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(84), NINE_VOLT_ANIM_OLLIE_WON,
                          118, 123, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS(92), NINE_VOLT_ANIM_RIDE, 120,
                          125, MOTION_CURVE_EASE_IN);
  stage->nineVolt.motion.control.loop = 0;
  stage->coinMain.x = 0;
  stage->coinMain.y = 0;
  ClearMotion(&stage->coinMain.motion);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP,
                          -24, -24, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(12), NINE_VOLT_ANIM_KEEP, -24,
                          -24, MOTION_CURVE_HOLD);
  PushAnimationKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(13), NINE_VOLT_ANIM_COIN, 124, 48,
                        MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_COIN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(22), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(24), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(26), NINE_VOLT_ANIM_COIN, 124,
                          -16, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(27), NINE_VOLT_ANIM_COIN, -24,
                          -24, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(42), NINE_VOLT_ANIM_COIN, -24,
                          -24, MOTION_CURVE_EASE_IN);
  PushAnimationKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(43), NINE_VOLT_ANIM_COIN, 124, 48,
                        MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_COIN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(52), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(54), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(56), NINE_VOLT_ANIM_COIN, 124,
                          -16, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(57), NINE_VOLT_ANIM_COIN, -24,
                          -24, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(72), NINE_VOLT_ANIM_COIN, -24,
                          -24, MOTION_CURVE_EASE_IN);
  PushAnimationKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(73), NINE_VOLT_ANIM_COIN, 124, 48,
                        MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, NINE_VOLT_SOUND_COIN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(82), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(84), NINE_VOLT_ANIM_COIN, 124,
                          -48, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(86), NINE_VOLT_ANIM_COIN, 124,
                          -16, MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinMain.motion, NINE_VOLT_TICKS(87), NINE_VOLT_ANIM_COIN, -24,
                          -24, MOTION_CURVE_EASE_IN);
  stage->coinMain.motion.control.loop = 0;
  stage->coinSub.x = 0;
  stage->coinSub.y = 0;
  ClearMotion(&stage->coinSub.motion);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, -24,
                          -24, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(12), NINE_VOLT_ANIM_KEEP, -24,
                          -24, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(13), NINE_VOLT_SUB_COIN, 124, 240,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(22), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(24), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(26), NINE_VOLT_SUB_COIN, 124, 176,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(27), NINE_VOLT_SUB_COIN, -24, -24,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(42), NINE_VOLT_SUB_COIN, -24, -24,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(43), NINE_VOLT_SUB_COIN, 124, 240,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(52), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(54), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(56), NINE_VOLT_SUB_COIN, 124, 176,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(57), NINE_VOLT_SUB_COIN, -24, -24,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(72), NINE_VOLT_SUB_COIN, -24, -24,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(73), NINE_VOLT_SUB_COIN, 124, 240,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(82), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_OUT);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(84), NINE_VOLT_SUB_COIN, 124, 144,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(86), NINE_VOLT_SUB_COIN, 124, 176,
                          MOTION_CURVE_EASE_IN);
  PushShownMotionKeyframe(&stage->coinSub.motion, NINE_VOLT_TICKS(87), NINE_VOLT_SUB_COIN, -24, -24,
                          MOTION_CURVE_EASE_IN);
  stage->coinSub.motion.control.loop = 0;
  stage->headSoundPlayed = 0;
}
