/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableMainExtPaletteAlt main_02090dfc_usa_m2c
#define DisableSubBgExtPalette main_02090ca8_usa_m2c
#define DisableMainDisplayCaptureAlt main_02090dd8_usa_m2c
#define ClearIrqFlag_021d45b4 main_02090e98_usa_m2c
#define ClearIrqFlag_021d45b2 main_02090e84_usa_m2c
#define DisableSubBgExtPaletteAlt main_02090ed4_usa_m2c
#define GetHeaderU16_14 main_02090f2c_usa_m2c
#define ClearIrqFlag_021d45a8 main_02090e20_usa_m2c
#define ClearIrqFlag_021d45a6 main_02090e5c_usa_m2c
#define ClearIrqFlag_021d45a4 main_02090dc4_usa_m2c
#define ClearIrqFlag_021d45a2 main_02090db0_usa_m2c
#define GetHeaderU16_12 main_02090f1c_usa_m2c
#define SetBlendFadeBrightness main_02091460_usa_m2c
#define GetHeaderU16_02 main_02090efc_usa_m2c
#define DisableSubObjExtPaletteAlt main_02090eac_usa_m2c
#define ClearIrqFlag_021d45ac main_02090e48_usa_m2c
#define SetDisplayBlendParams main_02091418_usa_m2c
#define ClearIrqFlag_021d45aa main_02090e34_usa_m2c
#define GX_DisableBankForLCDC main_02090e70_usa_m2c
#define GetHeaderU16_04 main_02090f0c_usa_m2c
#define disableBankForX_ target_02090cd0
#define TakeAndProcessPendingFlags target_02090bf0
#define ClearIrqFlag_021d45a2_bss_021d45a2 target_021d45a2
#define ClearIrqFlag_021d45a4_bss_021d45a4 target_021d45a4
#define ClearIrqFlag_021d45a6_bss_021d45a6 target_021d45a6
#define ClearIrqFlag_021d45aa_bss_021d45aa target_021d45aa
#define ClearIrqFlag_021d45ac_bss_021d45ac target_021d45ac
#define ClearIrqFlag_021d45b2_bss_021d45b2 target_021d45b2
#define ClearIrqFlag_021d45b4_bss_021d45b4 target_021d45b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TakeAndProcessPendingFlags();
 disableBankForX_();
extern u16 target_021d45a0;
extern u16 ClearIrqFlag_021d45a2_bss_021d45a2;
extern u16 ClearIrqFlag_021d45a4_bss_021d45a4;
extern u16 ClearIrqFlag_021d45a6_bss_021d45a6;
extern u16 target_021d45a8;
extern u16 ClearIrqFlag_021d45aa_bss_021d45aa;
extern u16 ClearIrqFlag_021d45ac_bss_021d45ac;
extern u16 target_021d45ae;
extern u16 target_021d45b0;
extern u16 ClearIrqFlag_021d45b2_bss_021d45b2;
extern u16 ClearIrqFlag_021d45b4_bss_021d45b4;
extern u16 target_021d45b6;
extern u16 target_021d45b8;

void DisableMainExtPaletteAlt(void) {
    *(s32 *)0x04000000 &= ~0x80000000;
    disableBankForX_(&target_021d45b0);
}

void DisableSubBgExtPalette(void) {
    *(s32 *)0x04001000 &= ~0x80000000;
    TakeAndProcessPendingFlags(&target_021d45b8);
}

void DisableMainDisplayCaptureAlt(void) {
    *(s32 *)0x04000000 &= ~0x40000000;
    disableBankForX_(&target_021d45ae);
}

void ClearIrqFlag_021d45b4(void) {
    disableBankForX_(&ClearIrqFlag_021d45b4_bss_021d45b4);
}

void ClearIrqFlag_021d45b2(void) {
    disableBankForX_(&ClearIrqFlag_021d45b2_bss_021d45b2);
}

void DisableSubBgExtPaletteAlt(void) {
    *(s32 *)0x04001000 &= ~0x80000000;
    disableBankForX_(&target_021d45b8);
}

u16 GetHeaderU16_14(void) {
    return M2C_FIELD(&target_021d45a0, u16 *, 0x14);
}

void ClearIrqFlag_021d45a8(void) {
    disableBankForX_(&target_021d45a8);
}

void ClearIrqFlag_021d45a6(void) {
    disableBankForX_(&ClearIrqFlag_021d45a6_bss_021d45a6);
}

void ClearIrqFlag_021d45a4(void) {
    disableBankForX_(&ClearIrqFlag_021d45a4_bss_021d45a4);
}

void ClearIrqFlag_021d45a2(void) {
    disableBankForX_(&ClearIrqFlag_021d45a2_bss_021d45a2);
}

u16 GetHeaderU16_12(void) {
    return M2C_FIELD(&target_021d45a0, u16 *, 0x12);
}

void SetBlendFadeBrightness(void *arg0, s32 arg1) {
    s32 temp_r2;
    u16 temp_r3;

    temp_r3 = M2C_FIELD(arg0, u16 *, 0);
    temp_r2 = temp_r3 & 0xC0;
    if (arg1 < 0) {
        if (temp_r2 == 0x80) {
            M2C_FIELD(arg0, u16 *, 0) = (u16) ((temp_r3 & ~0xC0) | 0xC0);
        }
        M2C_FIELD(arg0, s16 *, 4) = (s16) (0 - arg1);
        return;
    }
    if (temp_r2 == 0xC0) {
        M2C_FIELD(arg0, u16 *, 0) = (u16) ((temp_r3 & ~0xC0) | 0x80);
    }
    M2C_FIELD(arg0, s16 *, 4) = (s16) arg1;
}

u16 GetHeaderU16_02(void) {
    return M2C_FIELD(&target_021d45a0, u16 *, 2);
}

void DisableSubObjExtPaletteAlt(void) {
    *(s32 *)0x04001000 &= ~0x40000000;
    disableBankForX_(&target_021d45b6);
}

void ClearIrqFlag_021d45ac(void) {
    disableBankForX_(&ClearIrqFlag_021d45ac_bss_021d45ac);
}

void SetDisplayBlendParams(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    M2C_FIELD(arg0, s16 *, 2) = (s16) (arg3 | (arg4 << 8));
    if (arg5 < 0) {
        M2C_FIELD(arg0, s16 *, 0) = (s16) (arg1 | 0xC0 | (arg2 << 8));
        M2C_FIELD(arg0, s16 *, 4) = (s16) (0 - arg5);
        return;
    }
    M2C_FIELD(arg0, s16 *, 0) = (s16) (arg1 | 0x80 | (arg2 << 8));
    M2C_FIELD(arg0, s16 *, 4) = (s16) arg5;
}

void ClearIrqFlag_021d45aa(void) {
    disableBankForX_(&ClearIrqFlag_021d45aa_bss_021d45aa);
}

void GX_DisableBankForLCDC(void) {
    disableBankForX_(&target_021d45a0);
}

u16 GetHeaderU16_04(void) {
    return M2C_FIELD(&target_021d45a0, u16 *, 4);
}

