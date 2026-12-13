/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceTrackToMidpoint main_0200d420_usa_AdvanceTrackToMidpoint
#define AdvanceKeyframes target_0200cdc4
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" void AdvanceKeyframes(WidgetMotion *, int);

/* Moves a motion to half the time of its last keyframe, if it has not
 * passed that point yet in the direction it plays. */
extern "C" void AdvanceTrackToMidpoint(WidgetMotion *motion) {
  int middle = (motion->keyframes[motion->keyframeCount - 1].time << 12) / 2;
  if (motion->control.reverse) {
    if (motion->time > middle)
      AdvanceKeyframes(motion, motion->time - middle);
  } else if (motion->time < middle)
    AdvanceKeyframes(motion, middle - motion->time);
}
