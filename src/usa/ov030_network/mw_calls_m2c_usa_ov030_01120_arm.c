/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_SetParam_ target_0222de38
#define DWCi_GXlInvisible target_02243524
#define DWCi_CMNlStep target_02229ea0
#define LoadBgScreenDataD target_02091c04
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_ANIMElEnd target_02229564
#define DWCi_CMNlButton target_02229ef0
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_EFFlFade target_022429e0
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define GX_LoadBGPltt target_0209182c
#define LoadBgCharDataE target_02091e44
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlDisable target_02229820
#define DWCi_HLlLoad target_0222a320
#define DWCi_SetParam2_ target_0222de74
#define scenesetselectap_initGraphics target_02238ed0
#define InitProfileSprites target_02238fe0
#define scenesetselectap_dispFocus target_02239650
#define DWCi_SEARCHlEnd target_0223c11c
#define DWCi_SEARCHlBegin target_0223c150
#define LoadNetworkProfile target_0223c9fc
#define InitSetupWindow target_0223e494
#define str_char_xb4Multi_nsc_l_022514e0 target_022514e0
#define str_char_jbBgStep3_ncg_l_022514f4 target_022514f4
#define str_char_ybBgStep3_ncl_l_0225150c target_0225150c
#define str_char_xb4Multi_nsc_l_02251524 target_02251524
#define str_char_jbBgStep3_ncg_l_02251538 target_02251538
#define str_char_ybBgStep3_ncl_l_02251550 target_02251550
#define str_char_xb4Multi_nsc_l_02251568 target_02251568
#define DWCi_RAKUlGetState target_0222e530
#define DWCi_SEARCHlStop target_0223c250
#define scenesetselectap_procInit target_022390e8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ANIMElInitEx();
 DWCi_ANIMElEnd();
 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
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
 target_0222e4a0();
 target_0222e50c();
 target_02238574();
 target_022389f4();
 scenesetselectap_initGraphics();
 InitProfileSprites();
 scenesetselectap_dispFocus();
 target_0223c0e8();
 DWCi_SEARCHlEnd();
 DWCi_SEARCHlBegin();
 LoadNetworkProfile();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
 DWCi_EFFlFade();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern M2C_UNK GX_LoadBGPltt;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK str_char_xb4Multi_nsc_l_022514e0;
extern M2C_UNK str_char_jbBgStep3_ncg_l_022514f4;
extern M2C_UNK str_char_ybBgStep3_ncl_l_0225150c;
extern M2C_UNK str_char_xb4Multi_nsc_l_02251524;
extern M2C_UNK str_char_jbBgStep3_ncg_l_02251538;
extern M2C_UNK str_char_ybBgStep3_ncl_l_02251550;
extern M2C_UNK str_char_xb4Multi_nsc_l_02251568;
extern M2C_UNK target_0225576c;
extern u8 target_02255764;
extern u8 target_02255768;
s32 DWCi_BTNlIsEnd();
s32 DWCi_RAKUlGetState();
s32 DWCi_SEARCHlStop();
s32 target_022429bc();
void * target_0223c5d8();
void * target_022438b4();
void target_02231fac();
void target_02237aa8();
void target_0223861c();
void target_022386b0();
void target_02238760();
void target_022387f4();
void target_02238940();
void target_02238a9c();
void target_02238b2c();
void scenesetselectap_procInit();
void DWCi_SceneSetSelectWay();

void ov030_02238574_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_022514f4, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_0225150c, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_02251524, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022389f4_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_02251538, &LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_02251550, &GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_02251568, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238e70_usa_m2c(void) {
    void *temp_r0;

    temp_r0 = target_022438b4(0x20, 4);
    M2C_FIELD(&target_0225576c, void **, 4) = temp_r0;
    M2C_FIELD(temp_r0, s8 *, 0x1D) = 0;
    scenesetselectap_initGraphics();
    DWCi_HLlLoad(1);
    target_02229cf4(0x2F, -1, 0);
    DWCi_CMNlStep(0);
    InitProfileSprites();
    scenesetselectap_dispFocus();
    DWCi_ChangeScene(scenesetselectap_procInit);
}

void ov030_0223832c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_022514e0, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238780_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_02255764 == 0) {
        DWCi_BTNlEnd();
    }
    if (target_02255764 == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(target_022387f4);
}

void ov030_02238518_usa_m2c(void) {
    target_02255764 = 0;
    target_02238574();
    target_0222a37c();
    target_02229cf4(0x37, -1, 0);
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x24);
    DWCi_ANIMElInitEx(0);
    target_0223d1e0(0xB);
    DWCi_ChangeScene(target_0223861c);
}

void ov030_022388bc_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = DWCi_RAKUlGetState();
    switch (temp_r0) {
    case 1:
        target_02255764 = 1;
        DWCi_ChangeScene(target_02238760);
        return;
    case 4:
        target_02255764 = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_02238940);
        return;
    }
}

void ov030_022387f4_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255764 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (target_02255764 == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_02255764 == 0) {
        target_0222e50c();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_02237aa8);
}

void ov030_02238670_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_0222e4a0();
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_022386b0);
}

void ov030_0223898c_usa_m2c(void) {
    M2C_FIELD(&target_02255768, s16 *, 2) = 0;
    M2C_FIELD(&target_02255768, u8 *, 0) = 0;
    target_022389f4();
    target_02229cf4(0x33, -1, 0);
    target_0222a37c();
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x33);
    DWCi_ANIMElInitEx(0);
    target_0223c0e8();
    DWCi_SEARCHlBegin();
    target_0223d1e0(0xA);
    DWCi_ChangeScene(target_02238a9c);
}

void ov030_02238d58_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    do {

    } while (DWCi_SEARCHlStop() == 0);
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    target_02229dc8();
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x15);
    if (target_02255768 != 1) {
        DWCi_SEARCHlEnd();
        LoadNetworkProfile(M2C_FIELD(target_0223c5d8(), u8 *, 0xF4));
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 1);
    DWCi_SetParam2_(0, 0);
    DWCi_ChangeScene(target_02231fac);
}

void ov030_02238af0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_02238b2c);
}

s32 ov030_022384f8_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

