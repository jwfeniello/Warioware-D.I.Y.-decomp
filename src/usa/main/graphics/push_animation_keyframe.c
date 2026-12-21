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
