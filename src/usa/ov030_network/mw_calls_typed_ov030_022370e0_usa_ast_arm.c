/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetlist_taskVBlank ov030_022370e0_usa_ast
#define gDwcUtilSettingsList target_0225574c
#define scenesetlist_taskVBlank_data_0224ec94 target_0224ec94
#define FX_DivS32 target_0208f7e8
#define FX_ModS32 target_0208f824
/* NAMES END */
#include "wwdiy/dwc_util.h"

extern u8 scenesetlist_taskVBlank_data_0224ec94[];     /* extra height above each row */
int FX_DivS32(int dividend, int divisor);
int FX_ModS32(int dividend, int divisor);

/* Task of the vertical blank: scrolls the two backgrounds with the list. */
void scenesetlist_taskVBlank(void) {
    int row;
    int part;
    int offset;
    int textOffset;

    if (gDwcUtilSettingsList.list->moved != 0) {
        row = FX_DivS32(gDwcUtilSettingsList.scroll, DWC_UTIL_SETTINGS_ROW_HEIGHT);
        part = FX_ModS32(gDwcUtilSettingsList.scroll, DWC_UTIL_SETTINGS_ROW_HEIGHT);
        offset = part - 51;
        offset = (offset << 16) & 0x1FF0000;
        textOffset = (part - 51) + ((u8 *)scenesetlist_taskVBlank_data_0224ec94)[row];    /* the cast changes the order */
        DWC_UTIL_MAIN_BG0OFS = offset;
        DWC_UTIL_MAIN_BG2OFS = (textOffset << 16) & 0x1FF0000;
        gDwcUtilSettingsList.list->moved = 0;
    }
}
