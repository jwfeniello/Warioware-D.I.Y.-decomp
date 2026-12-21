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

/* Loads the graphics of the list: the pattern behind the rows, kept in
 * memory (DWCi_SCREENl...) because it scrolls, and two palettes, the second
 * with lit buttons. */
void DWCUtilAddressSettings_LoadGraphics(void) {
    volatile u16 *subControl = (volatile u16 *)DWC_UTIL_SUB_BG0CNT,
            *mainControl = (volatile u16 *)DWC_UTIL_MAIN_BG1CNT;
    Path23 backPath = str_char_jb3ListBack_nsc_l;
    Path21 palettePath = str_char_ybBgStep2_ncl_l_0224ebf4;
    Path22 litPath = str_char_ybBgStep21_ncl_l_0224ec09;
    mainControl[1] = (mainControl[1] & 0x43) | 0xe18;
    DWCi_CMNlLoadResource(str_char_ybObjKb_ncl_l_022513f4, GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(str_char_jbBgStep2_ncg_l_02251408, GX_LoadBG3Char);
    DWCi_CMNlLoadResource(str_char_jbBgStep21_ncg_l, GX_LoadBG2Char);
    DWCi_CMNlLoadResource(&palettePath, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_jb3List_nsc_l, GX_LoadBG3Scr);
    gDwcUtilSettingsList.list->backScreen = DWCi_ARClReadEx(DWCi_Char(&backPath), 0, 4);
    DWCi_SCREENlInit(gDwcUtilSettingsList.list->backScreen);
    DWCi_SCREENlRenew();
    gDwcUtilSettingsList.list->palettes[0] = DWCi_ARClReadEx(DWCi_Char(&palettePath), 0, 4);
    gDwcUtilSettingsList.list->palettes[1] = DWCi_ARClReadEx(DWCi_Char(&litPath), 0, 4);
    subControl[0] = (subControl[0] & ~3) | 3;
    subControl[1] = (subControl[1] & ~3) | 3;
    subControl[-2048] = (subControl[-2048] & ~3) | 3;      /* background 0 of the main screen */
    mainControl[0] = (mainControl[0] & ~3) | 2;
    mainControl[1] = (mainControl[1] & ~3) | 3;
    mainControl[2] = (mainControl[2] & ~3) | 2;
}

}
