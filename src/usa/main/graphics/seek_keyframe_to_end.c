#include "wwdiy/widget.h"

extern unsigned int AdvanceKeyframes(WidgetMotion *, int);

/* Moves a motion straight to the end it plays towards: time 0 when it
 * plays backwards, the last keyframe's time otherwise (AdvanceKeyframes
 * scales the step by `speed`, so this is exact at normal speed). */
void SeekKeyframeToEnd(WidgetMotion *motion)
{
  if (motion->control.reverse) {
    AdvanceKeyframes(motion, motion->time);
    return;
  }
  AdvanceKeyframes(motion, (motion->keyframes[motion->keyframeCount - 1].time << 12) - motion->time);
}
