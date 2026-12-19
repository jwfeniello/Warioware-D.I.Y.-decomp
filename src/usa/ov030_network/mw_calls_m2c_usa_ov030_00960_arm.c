/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetaplist_procInit1 ov030_02232448_usa_m2c
#define scenesetaplist_taskVBlank ov030_022331d8_usa_m2c
#define scenesetaplist_scrollDown ov030_02233440_usa_m2c
#define scenesetaplist_scrollUp ov030_022333cc_usa_m2c
#define scenesetaplist_endScene1 ov030_02232ab0_usa_m2c
#define scenesetedit32_initGraphics ov030_0223367c_usa_m2c
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_TSKlForm target_02244b80
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlDisable target_02229820
#define DWCi_CMNlButton target_02229ef0
#define GX_LoadBGPltt target_0209182c
#define GX_LoadOBJPltt target_020918d8
#define LoadBgScreenDataD target_02091c04
#define LoadBgCharDataE target_02091e44
#define str_char_ybObjKb_ncl_l_022512f4 target_022512f4
#define str_char_jbBgStep3_ncg_l_02251308 target_02251308
#define str_char_ybBgStep3_ncl_l_02251320 target_02251320
#define str_char_xb4Edit_nsc_l target_02251338
#define FX_ModS32 target_0208f824
#define scenesetaplist_procInit2 target_02232484
#define scenesetaplist_endScene2 target_02232b20
#define scenesetaplist_taskUp target_02233084
#define scenesetaplist_taskDown target_02233140
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_ChangeScene();
 target_0223d1e0();
 DWCi_EFFlFade();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK GX_LoadOBJPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK str_char_ybObjKb_ncl_l_022512f4;
extern M2C_UNK str_char_jbBgStep3_ncg_l_02251308;
extern M2C_UNK str_char_ybBgStep3_ncl_l_02251320;
extern M2C_UNK str_char_xb4Edit_nsc_l;
extern u8 target_02255738;
s32 FX_ModS32();
s32 target_022429bc();
s32 DWCi_TSKlForm();
void scenesetaplist_procInit2();
void scenesetaplist_endScene2();
void scenesetaplist_taskUp();
void scenesetaplist_taskDown();

void scenesetaplist_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetaplist_procInit2);
}

void scenesetaplist_taskVBlank(void) {
    s32 temp_r1;

    if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x56) == 0) {
        return;
    }
    temp_r1 = 0x01FF0000 & ((FX_ModS32(M2C_FIELD(&target_02255738, u16 *, 2), 0x1C) - 0x32) << 0x10);
    M2C_FIELD((void *)0x04000010, s32 *, 0) = temp_r1;
    M2C_FIELD((void *)0x04000010, s32 *, 8) = temp_r1;
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x56) = 0U;
}

void scenesetaplist_scrollDown(void) {
    if ((M2C_FIELD(&target_02255738, u16 *, 2) == M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u16 *, 0x40)) || ((u32) M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x51) <= 4U)) {
        if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) != 0) {
            return;
        }
        target_0223d1e0(9);
        M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) = 1U;
        return;
    }
    target_0223d1e0(0x13);
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0x38) = DWCi_TSKlForm(0, scenesetaplist_taskDown, 0, 0x78);
}

void scenesetaplist_scrollUp(void) {
    if (M2C_FIELD(&target_02255738, u16 *, 2) == 0) {
        if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) != 0) {
            return;
        }
        target_0223d1e0(9);
        M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) = 1U;
        return;
    }
    target_0223d1e0(0x13);
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0x38) = DWCi_TSKlForm(0, scenesetaplist_taskUp, 0, 0x78);
}

void scenesetaplist_endScene1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x54) != 0) {
        DWCi_BTNlEnd();
    } else {
        DWCi_BTNlDisable();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x1D, 8);
    DWCi_ChangeScene(scenesetaplist_endScene2);
}

void scenesetedit32_initGraphics(void) {
    DWCi_CMNlLoadResource(&str_char_ybObjKb_ncl_l_022512f4, &GX_LoadOBJPltt);
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_02251308, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_02251320, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4Edit_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 2;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

