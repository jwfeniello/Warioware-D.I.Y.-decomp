/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushAnimationKeyframe main_0200d7bc_usa_m2c_sweep_sp2p4_frame_c
#define KeyframeVectorPushBack target_0200d4f0
/* NAMES END */
#include "wwdiy/widget.h"

int KeyframeVectorPushBack();

/* Adds a keyframe to a motion; the first one also becomes its offset. `time`
 * is in frames, `animation` and `sound` are -1 for none, `flags` are
 * MOTION_KEY_*. */
void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, short animation, short x, short y,
                           unsigned char curve, unsigned char flags, short sound) {
    MotionKeyframe keyframe;

    keyframe.animation = animation;
    keyframe.x = x;
    keyframe.y = y;
    keyframe.curve = curve;
    keyframe.sound = sound;
    keyframe.flags = flags;
    keyframe.time = time;
    if (motion->keyframeCount == 0) {
        motion->x = x;
        motion->y = y;
    }
    KeyframeVectorPushBack(&motion->keyframes, &keyframe);
}
