#include "wwdiy/dwc_core.h"

extern s32 DWCi_CELLlGetObj(void *, s32);
extern u8 target_0224e570[][2];        /* the palette of each button of a layout */
extern u8 target_0224e58c[];           /* how many buttons a layout has */
extern DwcUtilButton *gDwcUtilButton;
extern void button_disp(s32);
extern void DWCi_CELLlSetPriority(void *, s32, s32);
extern void DWCi_CEINlSet(s32, s32, void *);
extern void DWCi_TSKlDelete(s32, void *);

/* 16 frames after a button was pushed: the buttons look as usual again, at
 * the bottom (y 168); the task ends if it was asked to. */
void button_taskRelease(void *task)
{
    s32 count;
    s32 i;

    gDwcUtilButton->frames = gDwcUtilButton->frames + 1;
    if (gDwcUtilButton->frames < 0x10)
        return;
    count = target_0224e58c[gDwcUtilButton->layout];
    for (i = 0; i < count; i++) {
        u8 palette = target_0224e570[gDwcUtilButton->layout][i];
        void *object = (void *)DWCi_CELLlGetObj(gDwcUtilButton->cells[i], 0);

        DWCi_CEINlSet(0, palette, object);
        DWCi_CELLlSetPriority(gDwcUtilButton->cells[i], -1, 1);
    }
    button_disp(0xa8);
    gDwcUtilButton->frames = 0;
    gDwcUtilButton->pushed = -1;
    if (gDwcUtilButton->releasing == 0)
        return;
    gDwcUtilButton->releasing = 0;
    DWCi_TSKlDelete(0, task);
}
