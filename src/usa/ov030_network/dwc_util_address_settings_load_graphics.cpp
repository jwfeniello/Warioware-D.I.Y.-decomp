#include "wwdiy/dwc_util.h"

extern "C" {
struct Path21 {
    char text[21];
};
struct Path22 {
    char text[22];
};
struct Path23 {
    char text[23];
};
extern Path23 str_char_jb3ListBack_nsc_l;
extern Path21 str_char_ybBgStep2_ncl_l_0224ebf4;
extern Path22 str_char_ybBgStep21_ncl_l_0224ec09;

extern const char str_char_ybObjKb_ncl_l_022513f4[];
extern const char str_char_jbBgStep2_ncg_l_02251408[];
extern const char str_char_jbBgStep21_ncg_l[];
extern const char str_char_jb3List_nsc_l[];

#pragma always_inline on
static inline void *ReadResource(const char *path)
{
    return DWCi_ARClReadEx(path, 0, 4);
}

/* Loads the graphics of the list: the pattern behind the rows, kept in
 * memory (DWCi_SCREENl...) because it scrolls, and two palettes, the second
 * with lit buttons. */
void DWCUtilAddressSettings_LoadGraphics(void) {
    Path23 backPath = str_char_jb3ListBack_nsc_l;
    Path21 palettePath = str_char_ybBgStep2_ncl_l_0224ebf4;
    Path22 litPath = str_char_ybBgStep21_ncl_l_0224ec09;

    *(volatile u16 *)DWC_UTIL_MAIN_BG2CNT = (*(volatile u16 *)DWC_UTIL_MAIN_BG2CNT & 0x43) | 0xe18;
    DWCi_CMNlLoadResource(str_char_ybObjKb_ncl_l_022513f4, GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(str_char_jbBgStep2_ncg_l_02251408, GX_LoadBG3Char);
    DWCi_CMNlLoadResource(str_char_jbBgStep21_ncg_l, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(&palettePath, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_jb3List_nsc_l, GX_LoadBG3Scr);
    gDwcUtilSettingsList.list->backScreen = ReadResource(DWCi_Char(&backPath));
    DWCi_SCREENlInit(gDwcUtilSettingsList.list->backScreen);
    DWCi_SCREENlRenew();
    gDwcUtilSettingsList.list->palettes[0] = ReadResource(DWCi_Char(&palettePath));
    gDwcUtilSettingsList.list->palettes[1] = ReadResource(DWCi_Char(&litPath));
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_SUB_BG1CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG0CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG1CNT, 2);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG2CNT, 3);
    DWC_UTIL_SET_BG_PRIORITY(DWC_UTIL_MAIN_BG3CNT, 2);
}

}
