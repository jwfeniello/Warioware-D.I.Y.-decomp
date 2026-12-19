/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGraphicsPalette ov030_0222fa8c_usa_InitGraphicsPalette
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_Char target_02229e00
#define DWCi_ARClReadEx target_02241f84
#define str_char_ybBgOption_ncl_l target_0224ea18
#define str_char_ybBgOption1_ncl_l target_0224ea2e
#define str_char_jbBgOption_ncg_l target_022511dc
#define str_char_jb5OptMenu_nsc_l target_022511f4
#define LoadBgCharDataE target_02091e44
#define LoadBgScreenDataD target_02091c04
#define GX_LoadBGPltt target_0209182c
#define DWCi_BM_GetWiFiInfo target_02214378
#define MemCopyAsm target_020956d8
#define DC_FlushRange target_02093e28
#define DWCi_ARClRelease target_02242078
#define str_char_ybBgStep21_ncl_l_0224ec09 target_0224ec09
#define str_char_jb3ListBack_nsc_l target_0224ec1f
#define str_char_ybBgStep2_ncl_l_0224ebf4 target_0224ebf4
#define str_char_ybObjKb_ncl_l_022513f4 target_022513f4
#define str_char_jbBgStep2_ncg_l_02251408 target_02251408
#define str_char_jbBgStep21_ncg_l target_02251420
#define str_char_jb3List_nsc_l target_02251438
#define GX_LoadOBJPltt target_020918d8
#define LoadBgCharDataF target_02091ea4
#define LoadBgScreenDataE target_02091c64
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
struct Path22 {
  char path[22];
};
struct Path23 {
  char path[23];
};
struct Path21 {
  char path[21];
};
extern "C" {
extern Path22 str_char_ybBgOption_ncl_l, str_char_ybBgStep21_ncl_l_0224ec09;
extern Path23 str_char_ybBgOption1_ncl_l, str_char_jb3ListBack_nsc_l;
extern Path21 str_char_ybBgStep2_ncl_l_0224ebf4;
extern u8 str_char_jbBgOption_ncg_l[], str_char_jb5OptMenu_nsc_l[], str_char_ybObjKb_ncl_l_022513f4[],
    str_char_jbBgStep2_ncg_l_02251408[], str_char_jbBgStep21_ncg_l[], str_char_jb3List_nsc_l[], target_02255708[],
    target_0225574c[];
typedef void (*Load)(void *, int, int);
void LoadBgCharDataE(void *, int, int);
void LoadBgScreenDataD(void *, int, int);
void GX_LoadOBJPltt(void *, int, int);
void LoadBgCharDataF(void *, int, int);
void GX_LoadBGPltt(void *, int, int);
void LoadBgScreenDataE(void *, int, int);
void DWCi_CMNlLoadResource(void *, Load);
void *DWCi_Char(void *);
u8 *DWCi_ARClReadEx(void *, int, int);
void DWCi_BM_GetWiFiInfo(void *);
void MemCopyAsm(void *, void *, int);
void DC_FlushRange(void *, int);
void DWCi_ARClRelease(void *);
void target_0223b810(u8 *);
void target_0223b89c();
}
extern "C" void InitGraphicsPalette() {
  u8 *src;
  u8 *dst;
  int i;
  u8 *palette;
  Path22 first = str_char_ybBgOption_ncl_l;
  Path23 second = str_char_ybBgOption1_ncl_l;
  unsigned settings[5];
  DWCi_CMNlLoadResource(str_char_jbBgOption_ncg_l, LoadBgCharDataE);
  DWCi_CMNlLoadResource(str_char_jb5OptMenu_nsc_l, LoadBgScreenDataD);
  *(u8 **)(target_02255708 + 4) =
      DWCi_ARClReadEx(DWCi_Char(&second), 0, 4);
  palette = DWCi_ARClReadEx(DWCi_Char(&first), 0, 4);
  DWCi_BM_GetWiFiInfo(settings);
  if (*(unsigned long long *)settings == 0) {
    src = palette + 0xc0;
    dst = palette + 0x40;
    for (i = 0; i < 2; i++, src += 32, dst += 32)
      MemCopyAsm(src, dst, 32);
  }
  DC_FlushRange(palette, 512);
  GX_LoadBGPltt(palette, 0, 512);
  DWCi_ARClRelease(palette);
  *(volatile u16 *)0x4001008 = (*(volatile u16 *)0x4001008 & ~3) | 3;
  *(volatile u16 *)0x400100a = (*(volatile u16 *)0x400100a & ~3) | 3;
  *(volatile u16 *)0x400000a = (*(volatile u16 *)0x400000a & ~3) | 3;
  *(volatile u16 *)0x400000c = (*(volatile u16 *)0x400000c & ~3) | 3;
}
