/* Types used by the short functions of the main binary's engine range
 * (0x02000aac-0x02005b54) that wwdiy/system.h does not name yet: the step
 * sequence of the screens and the named bytes of TouchInput.pad808.
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_SYSTEM_SMALL_H
#define WWDIY_SYSTEM_SMALL_H
#include "wwdiy/system.h"

/* The step a screen is in and the one asked for next. The screens have their
 * own copies with their step names: TitleSequence, BoardSequence,
 * StaffSequence, EditorStateMachine. */
typedef struct StepSequence {
    int step;                      /* 0x00 */
    int next;                      /* 0x04 the step to start, STEP_NONE for none */
    int frames;                    /* 0x08 frames in the step */
    int time;                      /* 0x0C time in the step, 20.12 */
    int previousTime;              /* 0x10 `time` one frame ago */
} StepSequence;
SYSTEM_CHECK(sizeof(StepSequence) == 0x14);
#define STEP_NONE (-1)

/* TouchSample (wwdiy/system.h) with all of its halfwords named, as
 * GetTouchPosition returns it and the pen recordings hold it. */
typedef struct TouchPoint {
    unsigned short x;
    unsigned short y;
    unsigned short down;           /* 0x4 the pen touches */
    unsigned short invalid;        /* 0x6 bits 0 and 1: x and y are not measured; 3 while the pen is up */
} TouchPoint;
SYSTEM_CHECK(sizeof(TouchPoint) == sizeof(TouchSample));

/* TouchInput.pad808: the filtered state of the touch screen this frame
 * (UpdateTouchSamples, 0x02005070). */
typedef struct TouchState {
    TouchSample latest;            /* 0x808 (+0x00) the newest sample; rest[0] is "pen down" */
    unsigned char pressed;         /* 0x810 (+0x08) the pen went down this frame */
    unsigned char released;        /* 0x811 (+0x09) the pen went up this frame */
    unsigned char paused;          /* 0x812 (+0x0A) while set UpdateTouchSamples does nothing */
    unsigned char sampling;        /* 0x813 (+0x0B) the touch panel is being sampled */
} TouchState;
SYSTEM_CHECK(sizeof(TouchState) == 0x814 - 0x808);
#define TOUCH_STATE(touch) ((TouchState *)(touch)->pad808)
SYSTEM_FIELD(TouchInput, pad808, 0x808);

#endif
