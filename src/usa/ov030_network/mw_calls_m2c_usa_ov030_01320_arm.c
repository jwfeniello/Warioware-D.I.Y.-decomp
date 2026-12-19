/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCUtilSound_UpdateTask ov030_0223d268_usa_m2c
#define setting_ascii2hex ov030_0223d0c8_usa_m2c
#define DWCi_STEPlEnd ov030_0223d7c8_usa_m2c
#define DWCi_STEPlGet ov030_0223d8d0_usa_m2c
#define step_taskBegin5 ov030_0223d7a0_usa_m2c
#define gDwcUtilStepScreen target_022557b0
#define NNS_SndMain target_0208bf3c
#define DWCi_TSKlForm target_02244b80
#define step_taskEnd0 target_0223d8f0
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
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
