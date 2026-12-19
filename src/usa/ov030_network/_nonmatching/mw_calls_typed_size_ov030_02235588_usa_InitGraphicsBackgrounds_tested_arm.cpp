/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGraphicsBackgrounds ov030_02235588_usa_InitGraphicsBackgrounds
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_Char target_02229e00
#define DWCi_ARClReadEx target_02241f84
#define str_char_ybBgStep21_ncl_l_0224ec09 target_0224ec09
#define str_char_jb3ListBack_nsc_l target_0224ec1f
#define str_char_ybBgStep2_ncl_l_0224ebf4 target_0224ebf4
#define str_char_ybObjKb_ncl_l_022513f4 target_022513f4
#define str_char_jbBgStep2_ncg_l_02251408 target_02251408
#define str_char_jbBgStep21_ncg_l target_02251420
#define str_char_jb3List_nsc_l target_02251438
#define LoadBgCharDataE target_02091e44
#define GX_LoadOBJPltt target_020918d8
#define LoadBgCharDataF target_02091ea4
#define GX_LoadBGPltt target_0209182c
#define LoadBgScreenDataE target_02091c64
#define str_char_ybBgOption_ncl_l target_0224ea18
#define str_char_ybBgOption1_ncl_l target_0224ea2e
#define str_char_jbBgOption_ncg_l target_022511dc
#define str_char_jb5OptMenu_nsc_l target_022511f4
#define LoadBgScreenDataD target_02091c04
#define DWCi_BM_GetWiFiInfo target_02214378
#define MemCopyAsm target_020956d8
#define DC_FlushRange target_02093e28
#define DWCi_ARClRelease target_02242078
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
extern u8 str_char_jbBgOption_ncg_l[], str_char_jb5OptMenu_nsc_l[], str_char_ybObjKb_ncl_l_022513f4[], str_char_jbBgStep2_ncg_l_02251408[],
    str_char_jbBgStep21_ncg_l[], str_char_jb3List_nsc_l[], target_02255708[], target_0225574c[];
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

extern "C" void InitGraphicsBackgrounds() {
    volatile u16 *b = (volatile u16 *)0x4001008, *c = (volatile u16 *)0x400000a;
    Path23 first = str_char_jb3ListBack_nsc_l;
    Path21 second = str_char_ybBgStep2_ncl_l_0224ebf4;
    Path22 third = str_char_ybBgStep21_ncl_l_0224ec09;
    c[1] = (c[1] & 0x43) | 0xe18;
    DWCi_CMNlLoadResource(str_char_ybObjKb_ncl_l_022513f4, GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(str_char_jbBgStep2_ncg_l_02251408, LoadBgCharDataF);
    DWCi_CMNlLoadResource(str_char_jbBgStep21_ncg_l, LoadBgCharDataE);
    DWCi_CMNlLoadResource(&second, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(str_char_jb3List_nsc_l, LoadBgScreenDataE);
    (*(u8 ***)(target_0225574c + 8))[2] = DWCi_ARClReadEx(DWCi_Char(&first), 0, 4);
    target_0223b810((*(u8 ***)(target_0225574c + 8))[2]);
    target_0223b89c();
    (*(u8 ***)(target_0225574c + 8))[3] = DWCi_ARClReadEx(DWCi_Char(&second), 0, 4);
    (*(u8 ***)(target_0225574c + 8))[4] = DWCi_ARClReadEx(DWCi_Char(&third), 0, 4);
    b[0] = (b[0] & ~3) | 3;
    b[1] = (b[1] & ~3) | 3;
    b[-2048] = (b[-2048] & ~3) | 3;
    c[0] = (c[0] & ~3) | 2;
    c[1] = (c[1] & ~3) | 3;
    c[2] = (c[2] & ~3) | 2;
}
