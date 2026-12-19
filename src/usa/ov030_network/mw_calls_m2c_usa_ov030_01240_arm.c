/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define scenesetusbready1_button ov030_0223b448_usa_m2c
#define DWCi_SBlSet ov030_0223bb60_usa_m2c
#define scenesetusbready1_endScene1 ov030_0223b4b4_usa_m2c
#define scenesetusbready1_procInit1 ov030_0223b3a4_usa_m2c
#define scenesetusbready1_initGraphics ov030_0223b2c8_usa_m2c
#define scenesetusbready1_endScene2 ov030_0223b520_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_SetParam_ target_0222de38
#define CopyHalfwords target_020954f0
#define DWCi_BTNlEnd target_02229764
#define DWCi_GXlInvisible target_02243524
#define DWCi_TSKlForm target_02244b80
#define DWCi_TSKlDelete target_02244c28
#define scenesetusbready1_endScene target_0223b494
#define LoadBgScreenDataD target_02091c04
#define DWCi_ANIMElEnd target_02229564
#define DWCi_BTNlEnable target_02229808
#define DWCi_CMNlButton target_02229ef0
#define DWCi_USBAPlEnd target_0223df68
#define DWCi_USBAPlSetCallback target_0223e04c
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define GX_LoadBGPltt target_0209182c
#define LoadBgCharDataE target_02091e44
#define str_char_jbBgStep3_ncg_l_022516f4 target_022516f4
#define str_char_ybBgStep3_ncl_l_0225170c target_0225170c
#define str_char_jb4Usb_nsc_l target_02251724
#define DWCi_BTNlGet target_02229794
#define DWCi_BTNlIsEnd target_022297dc
#define scenesetusbready1_procInit2 target_0223b3d0
#define scenesetusbready1_procScene target_0223b3f8
#define scenesetusbready1_cbUsb target_0223b614
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 LoadBgScreenDataD();
 CopyHalfwords();
 DWCi_ANIMElEnd();
 DWCi_BTNlEnd();
 DWCi_BTNlEnable();
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 target_0223c0ac();
 target_0223d1e0();
 target_0223d248();
 DWCi_USBAPlEnd();
 DWCi_USBAPlSetCallback();
 DWCi_EFFlFade();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
 DWCi_TSKlForm();
 DWCi_TSKlDelete();
M2C_UNK GX_LoadBGPltt();
M2C_UNK LoadBgCharDataE();
extern M2C_UNK str_char_jbBgStep3_ncg_l_022516f4;
extern M2C_UNK str_char_ybBgStep3_ncl_l_0225170c;
extern M2C_UNK str_char_jb4Usb_nsc_l;
extern s32 *target_02255794;
extern u8 target_0225578c;
extern u8 target_02255790;
s32 DWCi_BTNlGet();
s32 DWCi_BTNlIsEnd();
s32 target_0223e818();
s32 target_022429bc();
void target_02238e70();
void target_0223ac7c();
void target_0223ae88();
void target_0223b15c();
void scenesetusbready1_procInit2();
void scenesetusbready1_procScene();
void scenesetusbready1_endScene();
void target_0223b520();
void scenesetusbready1_cbUsb();
void target_0223b99c();
void target_0223b9f4();

void ov030_0223b9f4_usa_m2c(M2C_UNK arg0) {
    CopyHalfwords(M2C_FIELD(&target_02255794, M2C_UNK **, 4), (M2C_UNK *)0x05000000, 0x200);
    DWCi_TSKlDelete(1, arg0);
}

void scenesetusbready1_button(void) {
    if (target_02255790 != 0) {
        return;
    }
    if (DWCi_BTNlGet() != 0) {
        return;
    }
    target_02255790 = 2;
    target_0223d248();
    target_0223d1e0(7);
    DWCi_ChangeScene(scenesetusbready1_endScene);
}

void ov030_0223b99c_usa_m2c(M2C_UNK arg0) {
    CopyHalfwords(M2C_FIELD(&target_02255794, M2C_UNK **, 4), M2C_FIELD(&target_02255794, M2C_UNK **, 8), 0x20);
    DWCi_TSKlDelete(1, arg0);
}

void DWCi_SBlSet(void) {
    target_0223c0ac();
}

void scenesetusbready1_endScene1(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if ((u32) (u8) (target_02255790 + 0xFE) <= 1U) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_0223b520);
}

s32 ov030_0223b214_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_0223b7a8_usa_m2c(void) {
    if (target_0223e818() != 0) {
        return;
    }
    if (target_02255790 == 1) {
        DWCi_ChangeScene(scenesetusbready1_endScene);
        return;
    }
    target_0223d1e0(0xB);
    DWCi_BTNlEnable();
    target_02255790 = 0;
    DWCi_USBAPlSetCallback(scenesetusbready1_cbUsb);
    DWCi_ChangeScene(scenesetusbready1_procScene);
}

void ov030_0223b0f8_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_0225578c == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_0223b15c);
}

void scenesetusbready1_procInit1(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(2);
    DWCi_ChangeScene(scenesetusbready1_procInit2);
}

void ov030_0223b960_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(&target_02255794, s32 *, 4) = (s32) (arg0 + (arg1 << 5));
    M2C_FIELD(&target_02255794, s32 *, 8) = (s32) ((arg2 << 5) + 0x05000000);
    DWCi_TSKlForm(1, target_0223b99c, 0, 0x78);
}

void scenesetusbready1_initGraphics(void) {
    DWCi_CMNlLoadResource(&str_char_jbBgStep3_ncg_l_022516f4, LoadBgCharDataE);
    DWCi_CMNlLoadResource(&str_char_ybBgStep3_ncl_l_0225170c, GX_LoadBGPltt);
    DWCi_CMNlLoadResource(&str_char_jb4Usb_nsc_l, LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void scenesetusbready1_endScene2(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255790 == 2) && (target_022429bc(1) != 0)) {
        return;
    }
    if (DWCi_BTNlIsEnd() == 0) {
        return;
    }
    DWCi_USBAPlEnd();
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if ((u32) (u8) (target_02255790 + 0xFE) <= 1U) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (target_02255790 == 2) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(target_02238e70);
        return;
    }
    if (target_02255790 == 3) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(target_0223ae88);
        return;
    }
    DWCi_SetParam_(0, 0);
    DWCi_ChangeScene(target_0223ac7c);
}

void ov030_0223b9c8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_02255794, s32 *, 4) = arg0;
    DWCi_TSKlForm(1, target_0223b9f4, 0, 0x78);
}

