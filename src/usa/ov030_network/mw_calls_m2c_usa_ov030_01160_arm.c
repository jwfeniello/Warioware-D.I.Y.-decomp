/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetselectap_endScene1 ov030_02239428_usa_m2c
#define scenesetselectway_procInit1 ov030_02239e14_usa_m2c
#define scenesetselectap_endScene ov030_022393ec_usa_m2c
#define scenesetselectap_procInit1 ov030_0223913c_usa_m2c
#define scenesetselectway_endScene1 ov030_0223a088_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_BTNlEnd target_02229764
#define DWCi_CMNlButton target_02229ef0
#define DWCi_GetParam2_ target_0222de88
#define DWCi_GXlVisible target_022434d0
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_BTNlDisable target_02229820
#define DWCi_CMNlStep target_02229ea0
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_ICONlInit target_0222a3ec
#define DWCi_STEPlEnd target_0223d7c8
#define GX_LoadBGPltt target_0209182c
#define LoadBgScreenDataD target_02091c04
#define LoadBgCharDataE target_02091e44
#define str_char_jbBgStep3_ncg_l_02251630 target_02251630
#define str_char_ybBgStep3_ncl_l_02251648 target_02251648
#define str_char_xb4Multi_nsc_l_02251660 target_02251660
#define scenesetselectap_procInit2 target_02239178
#define scenesetselectap_endScene2 target_022394ac
#define scenesetselectway_procInit2 target_02239e50
#define scenesetselectway_endScene2 target_0223a0ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ANIMElInitEx();
 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
 target_02229cf4();
 DWCi_CMNlLoadResource();
 DWCi_CMNlStep();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 target_0222a37c();
 DWCi_ICONlInit();
 DWCi_ChangeScene();
 DWCi_GetParam2_();
 target_0223a3f4();
 target_0223a49c();
 target_0223d1e0();
 DWCi_STEPlEnd();
 DWCi_EFFlFade();
 target_02242be0();
 DWCi_GXlVisible();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK str_char_jbBgStep3_ncg_l_02251630;
extern M2C_UNK str_char_ybBgStep3_ncl_l_02251648;
extern M2C_UNK str_char_xb4Multi_nsc_l_02251660;
extern M2C_UNK target_02255774;
extern s8 target_0225577c;
extern u8 target_0225576c;
s32 target_022429bc();
void * target_0223c5d8();
void scenesetselectap_procInit2();
void target_02239428();
void scenesetselectap_endScene2();
void scenesetselectway_procInit2();
void scenesetselectway_endScene2();
void target_0223a53c();
void target_0223a5a8();

void ov030_0223a3f4_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_02251630, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_02251648, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_02251660, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void scenesetselectap_endScene1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if ((M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 1) && ((M2C_FIELD(&target_0225576c, u8 *, 0) == 3) || (M2C_FIELD(target_0223c5d8(), u8 *, 0xE7) != 0xFF))) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(scenesetselectap_endScene2);
}

void scenesetselectway_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectway_procInit2);
}

void scenesetselectap_endScene(void) {
    if (M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 2) {
        DWCi_STEPlEnd();
    }
    DWCi_BTNlDisable();
    target_02242be0(8);
    DWCi_ChangeScene(target_02239428);
}

void ov030_0223a368_usa_m2c(void) {
    s32 sp0;

    target_0225577c = 0;
    target_0223a3f4();
    DWCi_GetParam2_(0, &sp0);
    if (sp0 == 0) {
        target_02229cf4(0x31, -1, 0);
    }
    DWCi_CMNlStep(2);
    if (sp0 == 0) {
        target_0222a37c();
    }
    DWCi_CMNlMsgDraw(0x2C);
    DWCi_ANIMElInitEx(0);
    target_0223a49c();
    DWCi_ICONlInit(0);
    target_0223d1e0(0xC);
    DWCi_ChangeScene(target_0223a53c);
}

void scenesetselectap_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectap_procInit2);
}

void ov030_0223a53c_usa_m2c(void) {
    s32 sp0;

    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_GetParam2_(0, &sp0);
    if (sp0 == 0) {
        DWCi_EFFlFade(2, 1, 1, 8);
        DWCi_GXlVisible(1, 1);
    }
    DWCi_ChangeScene(target_0223a5a8);
}

void scenesetselectway_endScene1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255774, u8 *, 2) != 0) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(scenesetselectway_endScene2);
}

