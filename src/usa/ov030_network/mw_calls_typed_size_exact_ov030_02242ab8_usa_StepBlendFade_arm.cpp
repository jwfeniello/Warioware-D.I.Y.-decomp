/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define effect_taskFade ov030_02242ab8_usa_StepBlendFade
#define gDwcUtilFadeTable target_0224efec
#define G2x_ChangeBlendBrightness_ target_02091460
#define gDwcUtilFades target_022557e0
#define FX_DivS32 target_0208f7e8
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
#include "wwdiy/dwc_move.h"

#pragma optimize_for_size off
/* One frame of a screen's fade; the task ends with it. The table is copied
 * byte by byte, as retail does. */
extern "C" void effect_taskFade(UtilTask *task, void *arg)
{
    UtilFade *fade = (UtilFade *)arg;
    UtilFadeTable table;
    table.flags[0] = gDwcUtilFadeTable.flags[0];
    table.flags[1] = gDwcUtilFadeTable.flags[1];
    table.flags[2] = gDwcUtilFadeTable.flags[2];
    table.flags[3] = gDwcUtilFadeTable.flags[3];
    table.finalLevel[0] = ((u8 *)gDwcUtilFadeTable.finalLevel)[0];
    table.finalLevel[1] = ((u8 *)gDwcUtilFadeTable.finalLevel)[1];
    table.finalLevel[2] = ((u8 *)gDwcUtilFadeTable.finalLevel)[2];
    table.finalLevel[3] = ((u8 *)gDwcUtilFadeTable.finalLevel)[3];
    fade->frame++;
    int level = FX_DivS32(fade->frame << 4, fade->length);
    u8 flags = table.flags[fade->type];
    if (flags & 1)
        level = 16 - level;
    if (flags & 0x10)
        level = -level;
    if (fade == gDwcUtilFades)
        G2x_ChangeBlendBrightness_(REG_BLEND_SUB, level);
    else
        G2x_ChangeBlendBrightness_(REG_BLEND_MAIN, level);
    if (fade->frame < fade->length)
        return;
    if (fade == gDwcUtilFades)
        G2x_ChangeBlendBrightness_(REG_BLEND_SUB, table.finalLevel[fade->type]);
    else
        G2x_ChangeBlendBrightness_(REG_BLEND_MAIN, table.finalLevel[fade->type]);
    fade->active = 0;
    DWCi_TSKlDelete(TASKS_VBLANK, task);
}
