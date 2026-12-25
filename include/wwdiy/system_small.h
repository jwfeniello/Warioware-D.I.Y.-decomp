/* Types used by the short functions of the main binary's engine range
 * (0x02000aac-0x02005b54) that wwdiy/system.h does not name yet: the step
 * sequence of the screens.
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

#endif
