/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMotionHop main_0200d840_usa_m2c_consensus_integers_sweep_sp2p4_cast_implicit
#define PushAnimationKeyframe target_0200d7bc
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/widget.h"

/* (motion, time, animation, x, y, curve, flags, sound) */
void PushAnimationKeyframe(void *, unsigned short, short, short, short, unsigned char, unsigned char, short);
void ClearMotion(void *);

/* A motion that repeats every 32 frames: up by `height` * 2 pixels in 16
 * frames, down again in 8, faster and faster, and 8 at rest (a hop). */
void SetMotionHop(WidgetMotion *motion, int height) {
    ClearMotion(motion);
    PushAnimationKeyframe(motion, 0, -1, 0, 0, MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN, -1);
    PushAnimationKeyframe(motion, 16, -1, 0, (0 - (short)(height * 2)), MOTION_CURVE_EASE_IN, MOTION_KEY_SHOWN, -1);
    PushAnimationKeyframe(motion, 24, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
    PushAnimationKeyframe(motion, 32, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
    motion->control.loop = 1;
}
