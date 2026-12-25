#include "wwdiy/widget.h"

extern "C" int EvaluateAnimationCurve(int curve, int x, int start, int end, int first, int last);

#pragma always_inline on
/* Whether the motion has not made its first step yet. */
static inline bool IsNotStarted(const WidgetMotion *motion) {
    return motion->keyframe == MOTION_NOT_STARTED;
}

/* std::vector's operator[]. */
static inline MotionKeyframe &KeyframeAt(WidgetMotion *motion, unsigned long index) {
    return motion->keyframes[index];
}

/* Shows the motion between two keyframes: everything of the earlier one, with
 * the offset interpolated by its curve, and its sound if it was reached in
 * this step. */
static inline void ShowBetweenKeyframes(WidgetMotion *motion, const MotionKeyframe *keyframe,
                                        const MotionKeyframe *next, bool reached) {
    motion->animation = keyframe->animation;
    motion->state.playOnce = (keyframe->flags & MOTION_KEY_PLAY_ONCE) != 0;
    motion->x = EvaluateAnimationCurve(keyframe->curve, motion->time >> 12, keyframe->time, next->time,
                                       keyframe->x, next->x);
    motion->y = EvaluateAnimationCurve(keyframe->curve, motion->time >> 12, keyframe->time, next->time,
                                       keyframe->y, next->y);
    motion->state.shown = (keyframe->flags & MOTION_KEY_SHOWN) != 0;
    motion->state.locked = (keyframe->flags & MOTION_KEY_LOCKED) != 0;
    if (reached)
        motion->sound = keyframe->sound;
    motion->keyframeTime = motion->time - (KeyframeAt(motion, motion->keyframe).time << 12);
}

/* Advances a motion by `ticks` (20.12 frames) times its speed, backwards when
 * it is reversed; nothing while it is paused. Walks over the keyframes on
 * the way and counts those with the event flag, wraps around at the end if it
 * loops, or else stops on the last (first) keyframe and sets the at-end
 * (at-start) state bit. The offset is interpolated between the two keyframes
 * around the new time with the earlier one's curve; the cell animation and
 * the shown, locked and play-once bits come from the earlier one, and its
 * sound when a keyframe was passed. */
extern "C" void AdvanceKeyframes(WidgetMotion *motion, int ticks) {
    if (motion->control.paused)
        return;
    if (ticks == 0)
        return;
    bool reached = IsNotStarted(motion);
    if (motion->control.reverse)
        ticks = -ticks;
    else if (motion->keyframe < 0)
        motion->keyframe = 0;
    motion->time += ticks * motion->speed / 4096;
    motion->events = 0;
    motion->state.atStart = 0;
    motion->state.atEnd = 0;
    motion->sound = -1;
    for (;;) {
        if (ticks >= 0) {
            while (motion->keyframe < motion->keyframeCount - 1) {
                if (reached) {
                    if (!motion->state.looped ||
                        KeyframeAt(motion, motion->keyframe).time >= motion->loopStart) {
                        if (KeyframeAt(motion, motion->keyframe).flags & MOTION_KEY_EVENT)
                            motion->events++;
                    }
                }
                if (motion->time < KeyframeAt(motion, motion->keyframe + 1).time << 12) {
                    ShowBetweenKeyframes(motion, &KeyframeAt(motion, motion->keyframe),
                                         &KeyframeAt(motion, motion->keyframe + 1), reached);
                    return;
                }
                reached = true;
                motion->keyframe++;
            }
        } else {
            while (motion->keyframe >= 0) {
                if (reached) {
                    if (KeyframeAt(motion, motion->keyframe).flags & MOTION_KEY_EVENT)
                        motion->events++;
                }
                if (motion->time >= KeyframeAt(motion, motion->keyframe).time << 12) {
                    ShowBetweenKeyframes(motion, &KeyframeAt(motion, motion->keyframe),
                                         &KeyframeAt(motion, motion->keyframe + 1), reached);
                    return;
                }
                reached = true;
                motion->keyframe--;
            }
        }
        if (!motion->control.loop)
            break;
        if (ticks >= 0) {
            if (reached) {
                if (KeyframeAt(motion, motion->keyframe).flags & MOTION_KEY_EVENT)
                    motion->events++;
            }
            motion->time -= KeyframeAt(motion, motion->keyframeCount - 1).time << 12;
            motion->time += motion->loopStart;
            motion->state.looped = 1;
            motion->keyframe = 0;
        } else {
            motion->time += KeyframeAt(motion, motion->keyframeCount - 1).time << 12;
            motion->state.looped = 1;
            motion->keyframe = motion->keyframeCount - 1;
        }
    }

    if (ticks >= 0) {
        motion->time = KeyframeAt(motion, motion->keyframeCount - 1).time << 12;
        motion->keyframe = motion->keyframeCount - 1;
        if (reached)
            motion->state.atEnd = 1;
    } else {
        motion->time = KeyframeAt(motion, 0).time << 12;
        motion->keyframe = -1;
        if (reached)
            motion->state.atStart = 1;
    }
    short last = motion->keyframe;
    if (last < 0)
        last = 0;
    if (reached) {
        if (KeyframeAt(motion, last).flags & MOTION_KEY_EVENT)
            motion->events++;
    }
    motion->animation = KeyframeAt(motion, last).animation;
    motion->x = KeyframeAt(motion, last).x;
    motion->y = KeyframeAt(motion, last).y;
    motion->state.shown = (KeyframeAt(motion, last).flags & MOTION_KEY_SHOWN) != 0;
    motion->state.locked = (KeyframeAt(motion, last).flags & MOTION_KEY_LOCKED) != 0;
    if (reached)
        motion->sound = KeyframeAt(motion, last).sound;
    motion->state.playOnce = (KeyframeAt(motion, last).flags & MOTION_KEY_PLAY_ONCE) != 0;
    motion->keyframeTime = 0;
}
