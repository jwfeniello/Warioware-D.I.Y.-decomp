/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RewindMotion main_0200d4b4_usa_flag_updates
/* NAMES END */
#include "wwdiy/widget.h"

/* The state byte, written with masks: bit-field writes compile
 * differently. */
#define STATE_BYTE(motion) (*(unsigned char *)&(motion)->state)

/* Rewinds a motion: time 0, no keyframe reached yet, no events, and the
 * at-start, at-end and looped states cleared. Its keyframes stay. */
void RewindMotion(WidgetMotion *motion) {
    motion->time = 0;
    motion->keyframeTime = 0;
    STATE_BYTE(motion) &= ~MOTION_LOOPED;
    motion->keyframe = MOTION_NOT_STARTED;
    motion->events = 0;
    STATE_BYTE(motion) &= ~MOTION_AT_START;
    STATE_BYTE(motion) &= ~MOTION_AT_END;
}
