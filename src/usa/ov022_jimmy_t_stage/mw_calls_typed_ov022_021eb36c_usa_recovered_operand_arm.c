/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_SlideBanner ov022_021eb36c_usa_recovered_operand
#define PushShownMotionKeyframe target_0200d75c
#define _s32_div_f target_020b3f68
#define ClearMotion target_0200d814
#define SetControlVisibility target_0200ea20
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

extern unsigned long long _s32_div_f(int, int);
extern void PushShownMotionKeyframe(void *, unsigned short, short, short, short, unsigned char);
extern void ClearMotion(void *);
extern void SetControlVisibility(void *, int);

/* STAGE_FRAMES, with the division written as a call to the runtime's
 * routine and its quotient kept in a 64-bit variable (its type here; a
 * plain / does not compile to the same code). */
#define FRAMES(ticks) _s32_div_f((ticks) * PLAY_TEMPO_BASE, gPlayTempo)

/* Slides a banner (enum JimmyTBottomSequence) through the bottom screen:
 * in from the right over ticks 16 to 30, held in the middle until 226,
 * out to the left by 240. The frame numbers are scaled by the tempo. */
void JimmyTStage_SlideBanner(JimmyTStage *stage, short sequence)
{
    unsigned long long out;
    unsigned long long hold;
    unsigned long long arrive;
    unsigned long long enter;

    stage->banner.x = 0;
    stage->banner.y = 0;
    ClearMotion(&stage->banner.motion);
    enter = FRAMES(16);
    PushShownMotionKeyframe(&stage->banner.motion, enter, sequence, 360, 80, MOTION_CURVE_LINEAR);
    arrive = FRAMES(30);
    PushShownMotionKeyframe(&stage->banner.motion, arrive, sequence, 128, 80, MOTION_CURVE_LINEAR);
    hold = FRAMES(226);
    PushShownMotionKeyframe(&stage->banner.motion, hold, sequence, 128, 80, MOTION_CURVE_LINEAR);
    out = FRAMES(240);
    PushShownMotionKeyframe(&stage->banner.motion, out, sequence, -104, 80, MOTION_CURVE_LINEAR);
    stage->banner.motion.control.loop = 0;
    SetControlVisibility(&stage->banner, 1);
}
