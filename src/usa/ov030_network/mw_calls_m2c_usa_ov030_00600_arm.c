/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_BTNlEnd ov030_02229764_usa_m2c
#define DWCi_BTNlSet ov030_022297a8_usa_m2c
#define button_taskStart1 ov030_02229938_usa_m2c
#define gDwcUtilButton target_02255668
#define DWCi_TSKlChangeFunc target_02244c20
#define button_taskMain target_02229988
#define button_taskEnd target_02229b14
/* NAMES END */
#include "wwdiy/dwc_core.h"

void DWCi_TSKlChangeFunc();
extern DwcUtilButton *gDwcUtilButton;
void button_taskMain();
void button_taskEnd();

/* The buttons at the bottom of the Wi-Fi settings screens: they slide out. */
void DWCi_BTNlEnd(void) {
    gDwcUtilButton->ending = 1;
    DWCi_TSKlChangeFunc(gDwcUtilButton->task, button_taskEnd);
}

/* Acts as if a button was pushed, unless one is. */
void DWCi_BTNlSet(s8 button) {
    if (gDwcUtilButton->pushed == -1) {
        gDwcUtilButton->pushed = button;
    }
}

/* Waits for 4 frames after the buttons slid in, then takes the input. */
void button_taskStart1(s32 task) {
    gDwcUtilButton->pushed = -1;
    gDwcUtilButton->frames = (u16) (gDwcUtilButton->frames + 1);
    if ((u32) gDwcUtilButton->frames < 4U) {
        return;
    }
    gDwcUtilButton->frames = 0U;
    DWCi_TSKlChangeFunc(task, button_taskMain);
}
