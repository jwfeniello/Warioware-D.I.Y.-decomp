/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
#define DWCi_CMNlButton target_02229ef0
#define DWCi_ANIMElEnd target_02229564
#define DWCi_CMNlLoadResource target_02229e60
#define DWCi_CMNlMsgDraw target_02229f28
#define DWCi_HLlLoad target_0222a320
#define DWCi_ICONlEnd target_0222a4a4
#define DWCi_SetParam_ target_0222de38
#define DWCi_MOVlEnd target_0222e14c
#define DWCi_MOVlChangeCallback target_0222e1c4
#define DWCi_SETTINGlEraseAll target_0223ce28
#define DWCi_FNTlDeleteBgLcd target_0224312c
#define DWCi_GXlInvisible target_02243524
#define LoadBgScreenDataD target_02091c04
#define str_char_yb5Multi_nsc_l_02251220 target_02251220
#define DWCi_MOVlIsEnd target_0222e1a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DWCi_ANIMElEnd();
 target_02229cf4();
 DWCi_CMNlLoadResource();
 DWCi_CMNlButton();
 DWCi_CMNlMsgDraw();
 DWCi_HLlLoad();
 DWCi_ICONlEnd();
 DWCi_ChangeScene();
 DWCi_SetParam_();
 DWCi_MOVlEnd();
 DWCi_MOVlChangeCallback();
 target_022307d8();
 DWCi_SETTINGlEraseAll();
 target_0223d1e0();
 target_0223d248();
 DWCi_FNTlDeleteBgLcd();
 DWCi_GXlInvisible();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK str_char_yb5Multi_nsc_l_02251220;
extern s8 target_02255718;
extern u8 target_02255714;
s32 DWCi_MOVlIsEnd();
s32 target_022429bc();
void target_02230210();
void target_02230354();
void target_0223043c();
void target_0223065c();
void target_02230858();
void target_022308d8();
void target_02230adc();
void target_02230cc4();

void ov030_02230410_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(5);
    DWCi_ChangeScene(target_0223043c);
}

void ov030_02230238_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if (DWCi_MOVlIsEnd() == 0) {
        return;
    }
    DWCi_ICONlEnd();
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_GXlInvisible(0, 0x15);
    DWCi_SetParam_(0, 1);
    if (target_02255714 == 0) {
        DWCi_ChangeScene(target_02230cc4);
        return;
    }
    if (target_02255714 == 2) {
        DWCi_ChangeScene(target_02230adc);
        return;
    }
    DWCi_ChangeScene(target_02230354);
}

void ov030_02230620_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(4);
    DWCi_ChangeScene(target_0223065c);
}

void ov030_02230790_usa_m2c(void) {
    target_02255718 = 0;
    target_022307d8();
    DWCi_HLlLoad(0x13);
    target_02229cf4(0x3C, -1, 0);
    DWCi_CMNlMsgDraw(0x1B);
    DWCi_ChangeScene(target_02230858);
}

void ov030_022307d8_usa_m2c(void) {
    DWCi_CMNlLoadResource(&str_char_yb5Multi_nsc_l_02251220, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022308ac_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    DWCi_CMNlButton(3);
    DWCi_ChangeScene(target_022308d8);
}

void ov030_022302cc_usa_m2c(s32 arg0) {
    if (arg0 == 2) {
        DWCi_SETTINGlEraseAll();
        target_02255714 = 1;
        target_0223d248();
        target_0223d1e0(0x10);
    } else if (arg0 == 3) {
        target_02255714 = 2;
        target_0223d248();
        target_0223d1e0(0x12);
    } else {
        target_02255714 = 0;
        target_0223d248();
        target_0223d1e0(0x12);
    }
    DWCi_MOVlChangeCallback(0);
    DWCi_MOVlEnd();
    DWCi_ChangeScene(target_02230210);
}

