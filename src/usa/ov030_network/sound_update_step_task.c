#include "wwdiy/dwc_move.h"

void DWCUtilSound_UpdateTask(UtilTask *task, void *arg)
{
    NNS_SndMain();
}

/* The value of a hexadecimal digit. */
int setting_ascii2hex(u32 character)
{
    if (character <= '9') {
        return character - '0';
    }
    if (character <= 'F') {
        return character - ('A' - 10);
    }
    return character - ('a' - 10);
}

/* Moves the step's pictures off the sub screen. */
void DWCi_STEPlEnd(void)
{
    gDwcUtilStepScreen.row->leaving = 1;
    gDwcUtilStepScreen.row->task = DWCi_TSKlForm(TASKS_MAIN, step_taskEnd0, 0, 120);
}

/* Whether the step's pictures are still moving. */
int DWCi_STEPlGet(void)
{
    if (gDwcUtilStepScreen.row->task != 0) {
        return 1;
    }
    return 0;
}

/* The last part of the pictures' entry: they are in place. */
void step_taskBegin5(UtilTask *task)
{
    DWCi_TSKlDelete(TASKS_MAIN, task);
    gDwcUtilStepScreen.row->task = 0;
}
