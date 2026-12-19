/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmenu_initGraphics ov030_0222fa8c_usa_InitGraphicsPalette
#define str_char_ybBgOption_ncl_l target_0224ea18
#define str_char_ybBgOption1_ncl_l target_0224ea2e
#define str_char_jbBgOption_ncg_l target_022511dc
#define str_char_jb5OptMenu_nsc_l target_022511f4
#define DWCi_BM_GetWiFiInfo target_02214378
#define MI_CpuCopy8 target_020956d8
#define DC_FlushRange target_02093e28
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_ARClReadEx target_02241f84
#define DWCi_Char target_02229e00
#define GX_LoadBG2Char target_02091e44
#define GX_LoadBG2Scr target_02091c04
#define gDwcUtilOptionMenu target_02255708
#define GX_LoadBGPltt target_0209182c
#define DWCi_ARClRelease target_02242078
/* NAMES END */
#include "wwdiy/dwc_util.h"

struct Path22 {
    char text[22];
};
struct Path23 {
    char text[23];
};
extern "C" {
extern Path22 str_char_ybBgOption_ncl_l;
extern Path23 str_char_ybBgOption1_ncl_l;
extern const char str_char_jbBgOption_ncg_l[], str_char_jb5OptMenu_nsc_l[];
void DWCi_BM_GetWiFiInfo(void *info);
void MI_CpuCopy8(const void *source, void *target, int size);
void DC_FlushRange(const void *data, int size);
}

/* Loads the background. Until the console has a Wi-Fi ID, the palettes of
 * two of the buttons are replaced (probably: they are greyed out). */
extern "C" void sceneoptmenu_initGraphics() {
    u8 *source;
    u8 *target;
    int i;
    u8 *palette;
    Path22 path = str_char_ybBgOption_ncl_l;
    Path23 litPath = str_char_ybBgOption1_ncl_l;
    unsigned wifiInfo[5];

    DWCi_CMNlLoadResource(str_char_jbBgOption_ncg_l, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(str_char_jb5OptMenu_nsc_l, GX_LoadBG2Scr);
    gDwcUtilOptionMenu.palette = DWCi_ARClReadEx(DWCi_Char(&litPath), 0, 4);
    palette = (u8 *)DWCi_ARClReadEx(DWCi_Char(&path), 0, 4);
    DWCi_BM_GetWiFiInfo(wifiInfo);
    if (*(unsigned long long *)wifiInfo == 0) {
        source = palette + 0xc0;
        target = palette + 0x40;
        for (i = 0; i < 2; i++, source += 32, target += 32)
            MI_CpuCopy8(source, target, 32);
    }
    DC_FlushRange(palette, 512);
    GX_LoadBGPltt(palette, 0, 512);
    DWCi_ARClRelease(palette);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
}
