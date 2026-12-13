/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SeekKeyframeToEnd main_0200d3d8_usa_cache_types
#define AdvanceKeyframes target_0200cdc4
/* NAMES END */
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
