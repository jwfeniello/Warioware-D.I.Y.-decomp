/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnGameOver ov025_021ee514_usa_SetUpSceneMotion
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define PlaySoundIfEnabled target_02005b84
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(void *control, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                             int curve);
void PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onGameOver (slot 70): "GAME OVER" crosses the bottom screen. */
extern "C" void NineVoltStage_OnGameOver(NineVoltStage *stage) {
  SetControlVisibility(&stage->play.stepList, 1);
  SetControlVisibility(&stage->message, 0);
  stage->message.x = 0;
  stage->message.y = 0;
  ClearMotion(&stage->message.motion);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, 336,
                          46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(20), NINE_VOLT_ANIM_GAME_OVER,
                          336, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(29), NINE_VOLT_ANIM_GAME_OVER,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(230), NINE_VOLT_ANIM_GAME_OVER,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(239), NINE_VOLT_ANIM_GAME_OVER,
                          -80, 46, MOTION_CURVE_LINEAR);
  stage->message.motion.control.loop = 0;
  stage->scoreScrollDone = 0;
  PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_GAME_OVER);
}
