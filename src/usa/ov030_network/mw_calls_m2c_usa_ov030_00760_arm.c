/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenemenu_button ov030_0222ecf0_usa_m2c
#define scenemenu_endScene2 ov030_0222edac_usa_m2c
#define scenemenu_procInit1 ov030_0222eb48_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_SetParam_ target_0222de38
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_CMNlButton target_02229ef0
#define DWCi_CEINlRelease target_022426f0
#define DWCi_EFFlFade target_022429e0
#define DWCi_GXlInvisible target_02243524
#define LoadBgScreenDataD target_02091c04
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlEnd target_02229764
#define DWCi_BTNlDisable target_02229820
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_FOCUSlDelete target_0222a254
#define DWCi_HLlLoad target_0222a320
#define scenemenu_dispPushButton target_0222eec4
#define InitSetupWindow target_0223e494
#define DWCi_ARClRelease target_02242078
#define str_char_yb5Multi_nsc_l_02251158 target_02251158
#define str_char_yb5Multi_nsc_l_0225116c target_0225116c
#define DWCi_SceneMenu target_0222e98c
#define scenemenu_procInit2 target_0222eb84
#define scenemenu_endScene target_0222ed40
#define DWCi_SceneOptMenu target_0222f9c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_BTNlEnd();
 DWCi_BTNlDisable();
 target_02229cf4();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 target_0222a090();
 DWCi_FOCUSlDelete();
 target_0222a30c();
 DWCi_HLlLoad();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 target_0222def4();
 target_0222df84();
 target_0222dff0();
 scenemenu_dispPushButton();
 target_0222ef4c();
 target_0223c5c4();
 target_0223d1e0();
 InitSetupWindow();
 DWCi_ARClRelease();
 DWCi_CEINlRelease();
 DWCi_EFFlFade();
 DWCi_GXlInvisible();
 target_022438b4();
 target_0224391c();
 target_02244c98();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK str_char_yb5Multi_nsc_l_02251158;
extern M2C_UNK str_char_yb5Multi_nsc_l_0225116c;
extern s32 target_022556f8;
extern u8 target_022556fc;
extern u8 target_02255704;
s32 DWCi_BTNlGet();
s32 target_0222dec0();
s32 target_022429bc();
void target_0222e64c();
void DWCi_SceneMenu();
void scenemenu_procInit2();
void scenemenu_endScene();
void target_0222efcc();
void target_0222f05c();
void target_0222f13c();
void target_0222f1c0();
void target_0222f278();
void DWCi_SceneOptMenu();
void target_02238e70();

void ov030_0222e640_usa_m2c(void) {
    target_0224391c();
}

void scenemenu_button(void) {
    s32 temp_r0;

    temp_r0 = DWCi_BTNlGet();
    switch (temp_r0) {
    case 0:
        target_0223d1e0(7);
        DWCi_ChangeScene(target_0222e64c);
        return;
    case 1:
        target_0223d1e0(6);
        scenemenu_dispPushButton();
        DWCi_ChangeScene(scenemenu_endScene);
        return;
    }
}

void scenemenu_endScene2(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_FOCUSlDelete();
    target_02229dc8();
    DWCi_ARClRelease(M2C_FIELD(&target_022556fc, s32 *, 4));
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x14);
    switch (M2C_FIELD(&target_022556fc, u8 *, 0)) {
    case 0:
        DWCi_SetParam_(1, 0);
        DWCi_ChangeScene(target_02238e70);
        return;
    case 1:
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
}

void ov030_0222f30c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_0225116c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0222e630_usa_m2c(M2C_UNK arg0) {
    target_022438b4(arg0, 0x20);
}

void ov030_0222e688_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02244c98(0, 0);
    target_02244c98(1, 0);
    DWCi_CEINlRelease(1);
    DWCi_CEINlRelease(0);
    target_0222a30c();
    target_0222a090();
    target_0222dff0(target_022556f8);
    target_0222df84();
    target_0223c5c4();
    target_0222def4();
}

void scenemenu_procInit1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenemenu_procInit2);
}

void ov030_0222f0d4_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = DWCi_BTNlGet();
    switch (temp_r0) {
    case 0:
        target_0223d1e0(7);
        DWCi_ChangeScene(target_0222f13c);
        return;
    case 1:
        target_0223d1e0(6);
        InitSetupWindow(0x18, 0, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(target_0222f278);
        return;
    }
}

void ov030_0222e918_usa_m2c(void) {
    s32 temp_r0;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    temp_r0 = target_0222dec0();
    switch (temp_r0) {
    case 0:
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneMenu);
        return;
    case 1:
        DWCi_SetParam_(1, 1);
        DWCi_ChangeScene(target_02238e70);
        return;
    }
}

void ov030_0222ef4c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_02251158, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0222f020_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(target_0222f05c);
}

void ov030_0222ef04_usa_m2c(void) {
    target_02255704 = 0;
    target_0222ef4c();
    DWCi_HLlLoad(0x12);
    target_02229cf4(0x3B, -1, 0);
    DWCi_CMNlMsgDraw(0x17);
    DWCi_ChangeScene(target_0222efcc);
}

void ov030_0222f15c_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_02255704 == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_0222f1c0);
}

