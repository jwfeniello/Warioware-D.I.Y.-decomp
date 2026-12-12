/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSubBg0CharData main_02091d24_usa_m2c
#define LoadBgScreenDataE main_02091c64_usa_m2c
#define LoadBgCharDataA main_02091cc4_usa_m2c
#define InitMainExtPaletteAddress main_0209205c_usa_m2c
#define LoadBgCharDataC main_02091d84_usa_m2c
#define LoadBgScreenDataD main_02091c04_usa_m2c
#define LoadBgScreenDataB main_02091b44_usa_m2c
#define LoadSubBg0ScreenData main_02091ae4_usa_m2c
#define LoadSubBg1CharData main_02091de4_usa_m2c
#define LoadBgCharDataF main_02091ea4_usa_m2c
#define LoadBgCharDataE main_02091e44_usa_m2c
#define SetCaptureControl main_02091670_usa_m2c
#define StoreGlobalValue main_02092154_usa_m2c
#define LoadSubBg1ScreenData main_02091ba4_usa_m2c
#define StoreGlobalValue18 main_02092210_usa_m2c
#define MI_DmaCopy32 target_02094f6c
#define Copy32 target_02095540
#define MI_DmaCopy16 target_0209505c
#define CopyHalfwords target_020954f0
#define DisableMainExtPalette target_02090c48
#define DisableSubObjExtPalette target_02090c80
#define DisableSubBgExtPalette target_02090ca8
#define GetSubBg0ScreenBase target_02090f70
#define G2_GetBG1ScrPtr target_02090f90
#define GetSubBg1ScreenBase target_02090fc4
#define G2_GetBG2ScrPtr target_02090fe4
#define G2_GetBG3ScrPtr target_020910dc
#define G2_GetBG0CharPtr target_020911d4
#define GetSubBg0CharBase target_02091208
#define G2_GetBG1CharPtr target_02091228
#define GetSubBg1CharBase target_0209125c
#define G2_GetBG2CharPtr target_0209127c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 MI_DmaCopy32();
 MI_DmaCopy16();
 CopyHalfwords();
 Copy32();
extern s32 target_020c7cac;
extern s32 target_021d45bc;
s32 DisableMainExtPalette();
s32 DisableSubObjExtPalette();
s32 DisableSubBgExtPalette();
s32 GetSubBg0ScreenBase();
s32 G2_GetBG1ScrPtr();
s32 GetSubBg1ScreenBase();
s32 G2_GetBG2ScrPtr();
s32 G2_GetBG3ScrPtr();
s32 G2_GetBG0CharPtr();
s32 GetSubBg0CharBase();
s32 G2_GetBG1CharPtr();
s32 GetSubBg1CharBase();
s32 G2_GetBG2CharPtr();
s32 target_020912cc();

void LoadSubBg0CharData(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = GetSubBg0CharBase();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void LoadBgScreenDataE(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG3ScrPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        MI_DmaCopy16(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    CopyHalfwords(arg0, temp_ip + arg1, arg2);
}

void LoadBgCharDataA(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG0CharPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void InitMainExtPaletteAddress(void) {
    s32 temp_r0;

    temp_r0 = DisableMainExtPalette();
    M2C_FIELD(&target_021d45bc, s32 *, 8) = temp_r0;
    switch (temp_r0) {
    case 0x0:
        return;
    case 0x40:
        M2C_FIELD(&target_021d45bc, s32 *, 4) = 0x06894000;
        return;
    case 0x20:
        M2C_FIELD(&target_021d45bc, s32 *, 4) = 0x06890000;
        return;
    }
}

void LoadBgCharDataC(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG1CharPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void LoadBgScreenDataD(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG2ScrPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        MI_DmaCopy16(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    CopyHalfwords(arg0, temp_ip + arg1, arg2);
}

void LoadBgScreenDataB(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG1ScrPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        MI_DmaCopy16(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    CopyHalfwords(arg0, temp_ip + arg1, arg2);
}

void LoadSubBg0ScreenData(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = GetSubBg0ScreenBase();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        MI_DmaCopy16(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    CopyHalfwords(arg0, temp_ip + arg1, arg2);
}

void LoadSubBg1CharData(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = GetSubBg1CharBase();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void LoadBgCharDataF(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = target_020912cc();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void LoadBgCharDataE(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = G2_GetBG2CharPtr();
    if ((target_020c7cac != -1) && (arg2 > 0x30U)) {
        MI_DmaCopy32(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    Copy32(arg0, temp_ip + arg1, arg2);
}

void SetCaptureControl(s32 arg0, s32 arg1, s16 arg2, s32 arg3, s32 arg4) {
    s32 var_r1;

    var_r1 = arg0 | (arg1 << 0x10) | (arg3 << 0x18);
    if (arg4 != 0) {
        var_r1 |= 0x8000;
    }
    M2C_FIELD((void *)0x04000350, s32 *, 0) = var_r1;
    M2C_FIELD((void *)0x04000350, s16 *, 4) = arg2;
}

void StoreGlobalValue(void) {
    target_021d45bc = DisableSubObjExtPalette();
}

void LoadSubBg1ScreenData(M2C_UNK arg0, s32 arg1, u32 arg2) {
    s32 temp_ip;

    temp_ip = GetSubBg1ScreenBase();
    if ((target_020c7cac != -1) && (arg2 > 0x1CU)) {
        MI_DmaCopy16(target_020c7cac, arg0, temp_ip + arg1, arg2);
        return;
    }
    CopyHalfwords(arg0, temp_ip + arg1, arg2);
}

void StoreGlobalValue18(void) {
    M2C_FIELD(&target_021d45bc, s32 *, 0x18) = DisableSubBgExtPalette();
}

