/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitAnimationTrack main_0200cd1c_usa_InitAnimationTrack
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" void ClearMotion(WidgetMotion *);

/* Sets a motion to its defaults: playing forwards at normal speed, no
 * offset, shown, then empties it (ClearMotion resets the time and
 * clears the keyframes). */
extern "C" void InitAnimationTrack(WidgetMotion *motion) {
  motion->time = 0;
  motion->keyframeTime = 0;
  motion->control.reverse = 0;
  motion->control.loop = 0;
  motion->control.paused = 0;
  motion->loopStart = 0;
  motion->speed = 0x1000;
  motion->keyframe = MOTION_NOT_STARTED;
  motion->animation = 0;
  motion->x = 0;
  motion->y = 0;
  motion->state.shown = 1;
  motion->state.locked = 0;
  motion->state.playOnce = 0;
  motion->events = 0;
  motion->sound = -1;
  motion->state.atStart = 0;
  motion->state.atEnd = 0;
  motion->state.looped = 0;
  ClearMotion(motion);
}
