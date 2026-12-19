/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_CMNlLoadResource target_02229e60
#define LoadBgScreenDataD target_02091c04
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GetParam2_ target_0222de88
#define DWCi_HLlLoad target_0222a320
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlInvisible target_02243524
#define DWCi_CMNlStep target_02229ea0
#define DWCi_CMNlButton target_02229ef0
#define DWCi_SetParam_ target_0222de38
#define DWCi_SetParam2_ target_0222de74
#define DWCi_SEARCHlEnd target_0223c11c
#define SaveNetworkProfile target_0223cadc
#define DWCi_STEPlEnd target_0223d7c8
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define GX_LoadBGPltt target_0209182c
#define LoadBgCharDataE target_02091e44
#define str_char_xb4Multi_nsc_l_02251674 target_02251674
#define str_char_xb4None_nsc_l_02251688 target_02251688
#define str_char_xb4Multi_nsc_l_0225169c target_0225169c
#define str_char_jbBgStep2_ncg_l_022516b0 target_022516b0
#define str_char_ybBgStep2_ncl_l_022516c8 target_022516c8
#define str_char_xb3Multi_nsc_l target_022516e0
#define DWCi_STEPlIsEnd target_0223dcf0
#define DWCi_SceneMenu target_0222e98c
#define DWCUtilAddressSettings_Init target_0223538c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02229cf4();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlStep();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 DWCi_HLlLoad();
 target_0222a37c();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_SetParam2_();
 DWCi_GetParam2_();
 target_0223a7e4();
 target_0223aa80();
 target_0223acbc();
 target_0223aed8();
 DWCi_SEARCHlEnd();
 SaveNetworkProfile();
 target_0223d1e0();
 DWCi_STEPlEnd();
 DWCi_EFFlFade();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK str_char_xb4Multi_nsc_l_02251674;
extern M2C_UNK str_char_xb4None_nsc_l_02251688;
extern M2C_UNK str_char_xb4Multi_nsc_l_0225169c;
extern M2C_UNK str_char_jbBgStep2_ncg_l_022516b0;
extern M2C_UNK str_char_ybBgStep2_ncl_l_022516c8;
extern M2C_UNK str_char_xb3Multi_nsc_l;
extern s8 target_0225578c;
extern u8 target_02255784;
extern u8 target_02255788;
s32 DWCi_STEPlIsEnd();
s32 target_022429bc();
void DWCi_SceneMenu();
void DWCUtilAddressSettings_Init();
void target_0223a850();
void target_0223a914();
void target_0223aaec();
void target_0223ad3c();
void target_0223af80();
void target_0223b010();

void ov030_0223aa28_usa_m2c(void) {
    s32 sp0;

    DWCi_SEARCHlEnd();
    DWCi_GetParam2_(0, &sp0);
    target_0223aa80();
    target_02229cf4(0x31, -1, 0);
    if (sp0 != 2) {
        target_0222a37c();
    }
    if (sp0 == 1) {
        SaveNetworkProfile();
    }
    DWCi_ChangeScene(target_0223aaec);
}

void ov030_0223acbc_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_0225169c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223aa80_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4None_nsc_l_02251688, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223ae88_usa_m2c(void) {
    target_0225578c = 0;
    target_0223aed8();
    DWCi_HLlLoad(8);
    target_02229cf4(0x38, -1, 0);
    DWCi_CMNlStep(1);
    DWCi_CMNlMsgDraw(0x27);
    DWCi_ChangeScene(target_0223af80);
}

void ov030_0223a914_usa_m2c(void) {
    s32 sp0;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_STEPlIsEnd() == 0) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    target_02229dc8();
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x15);
    DWCi_SetParam_(2, 1);
    DWCi_GetParam2_(0, &sp0);
    if (sp0 == 0) {
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene(DWCUtilAddressSettings_Init);
        return;
    }
    DWCi_ChangeScene(DWCi_SceneMenu);
}

void ov030_0223a8bc_usa_m2c(void) {
    s32 sp0;

    DWCi_GetParam2_(0, &sp0);
    if (sp0 != 0) {
        DWCi_STEPlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_0223a914);
}

void ov030_0223a7e4_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_02251674, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223a7b4_usa_m2c(void) {
    target_02255784 = 0;
    target_0223a7e4();
    DWCi_CMNlMsgDraw(0x2D);
    DWCi_ChangeScene(target_0223a850);
}

void ov030_0223afd4_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(6);
    DWCi_ChangeScene(target_0223b010);
}

void ov030_0223ac7c_usa_m2c(void) {
    target_02255788 = 0;
    target_0223acbc();
    DWCi_HLlLoad(8);
    DWCi_CMNlMsgDraw(0x29);
    target_0223d1e0(0x10);
    DWCi_ChangeScene(target_0223ad3c);
}

void ov030_0223aed8_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep2_ncg_l_022516b0, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep2_ncl_l_022516c8, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb3Multi_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

