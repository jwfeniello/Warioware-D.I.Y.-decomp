/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NineVoltStage_OnLevelUp ov025_021ed96c_usa_recovered_operand
#define PushShownMotionKeyframe target_0200d75c_a6
#define PlaySoundIfEnabled target_02005b84_a2
#define ClearMotion target_0200d814_a1
#define _s32_div_f target_020b3f68_a2
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

extern unsigned long long _s32_div_f(int, int);
extern void PlaySoundIfEnabled(unsigned char *player, int sound);
extern int PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                   short x, short y, unsigned char curve);
extern void ClearMotion(WidgetMotion *motion);

/* onLevelUp (slot 68): the way to the castle: 9-Volt pushes off and rides out
 * of the picture to the right. NineVoltStage_UpdateLevelUp does the rest. */
void NineVoltStage_OnLevelUp(NineVoltStage *stage)
{
    stage->castleStep = NINE_VOLT_CASTLE_LEAVING;
    stage->flagRaised = 0;
    stage->nineVolt.x = 0;
    stage->nineVolt.y = 0;
    ClearMotion(&stage->nineVolt.motion);
    PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(0), NINE_VOLT_ANIM_RIDE,
                            120, 125, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(19), NINE_VOLT_ANIM_RIDE,
                            120, 125, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(20), NINE_VOLT_ANIM_PUSH,
                            120, 125, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(&stage->nineVolt.motion, NINE_VOLT_TICKS_CALL(59), NINE_VOLT_ANIM_PUSH,
                            278, 125, MOTION_CURVE_EASE_OUT);
    stage->nineVolt.motion.control.loop = 0;
    PlaySoundIfEnabled(stage->play.music, NINE_VOLT_MUSIC_CASTLE_IN);
}
