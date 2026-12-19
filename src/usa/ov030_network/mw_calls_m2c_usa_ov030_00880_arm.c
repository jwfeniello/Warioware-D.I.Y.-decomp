/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sceneoptmovuser_initGraphics ov030_022310fc_usa_m2c
#define DWCi_ChangeScene target_0222de28
#define DWCi_EFFlFade target_022429e0
#define DWCi_CMNlLoadResource target_02229e60
#define LoadBgScreenDataD target_02091c04
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_GXlInvisible target_02243524
#define DWCi_BTNlEnd target_02229764
#define DWCi_CMNlButton target_02229ef0
#define DWCi_GXlVisible target_022434d0
#define DWCi_ANIMElInitEx target_02229494
#define DWCi_SetParam_ target_0222de38
#define DWCi_MOVlInit target_0222e060
#define DWCi_MOVlEnd target_0222e14c
#define DWCi_MOVlAdmitChild target_0222e1dc
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define str_char_yb5Multi_nsc_l_02251234 target_02251234
#define str_char_yb5Multi_nsc_l_02251248 target_02251248
#define str_char_jb5Move_nsc_l target_0225125c
#define str_char_yb5Multi_nsc_l_02251270 target_02251270
#define DWCi_MOVlIsEnd target_0222e1a8
#define DWCi_SceneOptMenu target_0222f9c4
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
 target_02229dc8();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_MOVlInit();
 DWCi_MOVlEnd();
 DWCi_MOVlAdmitChild();
 target_02230b0c();
 target_02230d00();
 target_02231470();
 target_0223d1e0();
 DWCi_EFFlFade();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlVisible();
 DWCi_GXlInvisible();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_022317a0;
extern M2C_UNK str_char_yb5Multi_nsc_l_02251234;
extern M2C_UNK str_char_yb5Multi_nsc_l_02251248;
extern M2C_UNK str_char_jb5Move_nsc_l;
extern M2C_UNK str_char_yb5Multi_nsc_l_02251270;
extern s8 target_02255728;
extern u8 target_02255718;
extern u8 target_0225571c;
extern u8 target_02255720;
extern u8 target_02255724;
s32 DWCi_MOVlIsEnd();
s32 target_0223e818();
s32 target_022429bc();
u8 target_02229cf4();
void DWCi_SceneOptMenu();
void target_022300dc();
void target_02230a24();
void target_02230b78();
void target_02230cc4();
void target_02230d80();
void target_02230de8();
void target_02230e24();
void target_02230f84();
void target_022312cc();
void target_02231328();
void target_022314f0();
void target_02231550();

void ov030_02231328_usa_m2c(void) {
    if (((M2C_FIELD(&target_02255724, u8 *, 0) != 0) || (M2C_FIELD(&target_02255724, u8 *, 1) == 0)) && (DWCi_MOVlIsEnd() == 0)) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_GXlInvisible(0, 0x15);
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        target_02229dc8();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_SetParam_(0, 1);
    if (M2C_FIELD(&target_02255724, u8 *, 0) != 0) {
        DWCi_ChangeScene(target_02230cc4);
        return;
    }
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        DWCi_GXlInvisible(1, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
        return;
    }
    DWCi_ChangeScene(target_022300dc);
}

void ov030_02231470_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_02251270, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022309c0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (target_02255718 == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_02230a24);
}

void ov030_02230adc_usa_m2c(void) {
    target_0225571c = 0;
    target_02230b0c();
    DWCi_CMNlMsgDraw(0x21);
    DWCi_ChangeScene(target_02230b78);
}

void sceneoptmovuser_initGraphics(void) {
    DWCi_CMNlLoadResource(&str_char_jb5Move_nsc_l, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02230d80_usa_m2c(void) {
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    if (target_02255720 != 0) {
        DWCi_EFFlFade(2, 1, 1, 8);
        DWCi_GXlVisible(1, 1);
    }
    DWCi_ChangeScene(target_02230de8);
}

void ov030_02231424_usa_m2c(void) {
    DWCi_MOVlInit(&target_022317a0);
    target_02255728 = 0;
    target_02231470();
    DWCi_CMNlMsgDraw(0x1C);
    DWCi_ANIMElInitEx(0);
    target_0223d1e0(0xB);
    DWCi_ChangeScene(target_022314f0);
}

void ov030_02230f20_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    DWCi_BTNlEnd();
    if (M2C_FIELD(&target_02255720, u8 *, 1) == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_02230f84);
}

void ov030_022312cc_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((M2C_FIELD(&target_02255724, u8 *, 0) == 0) && (M2C_FIELD(&target_02255724, u8 *, 1) == 1)) {
        DWCi_MOVlAdmitChild();
    } else {
        DWCi_MOVlEnd();
    }
    DWCi_ChangeScene(target_02231328);
}

void ov030_02231524_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(1);
    DWCi_ChangeScene(target_02231550);
}

void ov030_02230d00_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_02251248, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

s32 ov030_02231404_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_02230de8_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(target_02230e24);
}

void ov030_02230b0c_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_02251234, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02231270_usa_m2c(void) {
    if (target_0223e818() != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255724, u8 *, 1) == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(target_022312cc);
}

void ov030_02230cc4_usa_m2c(void) {
    target_02230d00();
    DWCi_CMNlMsgDraw(0x20);
    target_02255720 = target_02229cf4(0x3C, -1, 0);
    DWCi_ChangeScene(target_02230d80);
}

