/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMotionShake main_0200da28_usa_Function
#define PushAnimationKeyframe target_0200d7bc
#define gShakeOffsets target_020b7544
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

/* data_020b7544: the four shake directions, (-1, -1), (-1, 1), (1, -1)
 * and (1, 1). */
#define SHAKE_STEPS 4
struct ShakeTable {
    struct { s16 x, y; } p[SHAKE_STEPS];
};

extern "C" {
extern ShakeTable gShakeOffsets;
void ClearMotion(WidgetMotion *motion);
void PushAnimationKeyframe(WidgetMotion *motion, int time, int animation, int x, int y,
                           int curve, int flags, int sound);
}

/* Replaces a motion with a shake: every 2 frames until `frames` the offset
 * jumps to the next diagonal of `distance` pixels, then back to 0. */
extern "C" void SetMotionShake(WidgetMotion *motion, int distance, u32 frames)
{
    ShakeTable table = gShakeOffsets;
    int step = 0;
    u16 time;

    ClearMotion(motion);
    PushAnimationKeyframe(motion, 0, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
    for (time = 2; time < frames; time += 2) {
        PushAnimationKeyframe(motion, time, -1, (s16)(distance * table.p[step].x),
                              (s16)(distance * table.p[step].y), MOTION_CURVE_HOLD,
                              MOTION_KEY_SHOWN, -1);
        step = (step + 1) % SHAKE_STEPS;
    }
    PushAnimationKeyframe(motion, frames, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
}
