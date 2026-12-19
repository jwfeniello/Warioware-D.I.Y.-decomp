/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define InitSetupWindow target_0223e494
#define DWCi_EFFlFade target_022429e0
#define DWCi_BTNlDisable target_02229820
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GXlInvisible target_02243524
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_ANIMElEnd target_02229564
#define DWCi_BTNlEnd target_02229764
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_CMNlButton target_02229ef0
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define LoadBgScreenDataD target_02091c04
#define DWCi_BTNlIsEnd target_022297dc
#define DWCi_RAKUlGetState target_0222e530
#define DWCi_SceneSetSelectWay target_02239bb0
#define DWCi_RAKUlSetResult target_0222e5ec
#define str_char_xb4Multi_nsc_l_022514b8 target_022514b8
#define str_char_xb4Multi_nsc_l_022514cc target_022514cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ANIMElInitEx();
 DWCi_ANIMElEnd();
 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 target_0222a37c();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 target_0222e50c();
 DWCi_RAKUlSetResult();
 target_02237ae4();
 target_02237efc();
 target_0223832c();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
 DWCi_EFFlFade();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK str_char_xb4Multi_nsc_l_022514b8;
extern M2C_UNK str_char_xb4Multi_nsc_l_022514cc;
extern s8 target_02255760;
extern u8 target_02255758;
extern u8 target_0225575c;
s32 DWCi_BTNlIsEnd();
s32 DWCi_RAKUlGetState();
s32 target_022429bc();
void target_022379c0();
void target_02237b64();
void target_02237bc4();
void target_02237c74();
void target_02237d08();
void target_02237e54();
void target_02237ec0();
void target_02237f7c();
void target_02237fdc();
void target_0223808c();
void target_02238110();
void target_022382a4();
void target_022382f0();
void target_022383ac();
void DWCi_SceneSetSelectWay();

s32 ov030_02237ea0_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_02237ae4_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_022514b8, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02237dd0_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = DWCi_RAKUlGetState();
    switch (temp_r0) {
    case 2:
        target_02255758 = 1;
        DWCi_ChangeScene(target_02237c74);
        return;
    case 4:
        target_02255758 = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_02237e54);
        return;
    }
}

void ov030_02237fb0_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_02237fdc);
}

void ov030_02237aa8_usa_m2c(void) {
    target_02255758 = 0;
    target_02237ae4();
    target_0222a37c();
    DWCi_CMNlMsgDraw(0x25);
    DWCi_ANIMElInitEx(1);
    DWCi_ChangeScene(target_02237b64);
}

void ov030_02237c94_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_02255758 == 0) {
        DWCi_BTNlEnd();
    }
    if (target_02255758 == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_02237d08);
}

void ov030_02237ec0_usa_m2c(void) {
    target_0225575c = 0;
    target_02237efc();
    target_0222a37c();
    DWCi_CMNlMsgDraw(0x2A);
    DWCi_ANIMElInitEx(2);
    DWCi_ChangeScene(target_02237f7c);
}

void ov030_022380ac_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_0225575c == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_02238110);
}

void ov030_02237970_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    InitSetupWindow(0x44, 5, 1, -1, 0);
    DWCi_ChangeScene(target_022379c0);
}

void ov030_022381cc_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = DWCi_RAKUlGetState();
    switch (temp_r0) {
    case 3:
        target_0225575c = 1;
        target_0223d248();
        DWCi_RAKUlSetResult();
        DWCi_ChangeScene(target_0223808c);
        return;
    case 4:
        target_0225575c = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_022382a4);
        return;
    case 5:
        target_0225575c = 0;
        target_0223d248();
        target_0223d1e0(0x12);
        InitSetupWindow(0xE, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_022382a4);
        return;
    }
}

void ov030_02237efc_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_xb4Multi_nsc_l_022514cc, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238110_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_0225575c == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (target_0225575c == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    target_0222e50c();
    if (target_0225575c == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_022382f0);
}

s32 ov030_02237a88_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_022382f0_usa_m2c(void) {
    target_02255760 = 0;
    target_0223832c();
    target_0222a37c();
    DWCi_CMNlMsgDraw(0x26);
    target_0223d1e0(0x10);
    DWCi_ChangeScene(target_022383ac);
}

void ov030_02237d08_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255758 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (target_02255758 == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_02255758 == 0) {
        target_0222e50c();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_02237ec0);
}

void ov030_02237b98_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_02237bc4);
}

