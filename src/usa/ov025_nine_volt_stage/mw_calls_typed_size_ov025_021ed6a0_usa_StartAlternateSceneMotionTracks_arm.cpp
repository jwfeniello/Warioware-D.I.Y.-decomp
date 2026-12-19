/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnBoss ov025_021ed6a0_usa_StartAlternateSceneMotionTracks
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *sprite, int visible);
int _s32_div_f(int, int);
void ClearMotion(WidgetMotion *motion);
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, int animation, int x, int y,
                             int curve);
void PlaySoundIfEnabled(unsigned char *player, int sound);
}

/* onBoss (slot 66): 9-Volt rides on while the sky turns red
 * (NineVoltStage_UpdateBoss) and "BOSS STAGE" crosses the bottom screen. */
extern "C" void NineVoltStage_OnBoss(NineVoltStage *stage) {
  stage->bossSky = 1;
  PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_BOSS);
  stage->nineVolt.x = 0;
  stage->nineVolt.y = 0;
  ClearMotion(&stage->nineVolt.motion);
  PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_RIDE,
                          120, 125, MOTION_CURVE_HOLD);
  stage->nineVolt.motion.control.loop = 0;
  SetControlVisibility(&stage->message, 0);
  stage->message.x = 0;
  stage->message.y = 0;
  ClearMotion(&stage->message.motion);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_KEEP, 336,
                          46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(20), NINE_VOLT_ANIM_BOSS_STAGE,
                          336, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(29), NINE_VOLT_ANIM_BOSS_STAGE,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(230), NINE_VOLT_ANIM_BOSS_STAGE,
                          128, 46, MOTION_CURVE_LINEAR);
  PushShownMotionKeyframe(&stage->message.motion, NINE_VOLT_TICKS(239), NINE_VOLT_ANIM_BOSS_STAGE,
                          -96, 46, MOTION_CURVE_LINEAR);
  stage->message.motion.control.loop = 0;
}
