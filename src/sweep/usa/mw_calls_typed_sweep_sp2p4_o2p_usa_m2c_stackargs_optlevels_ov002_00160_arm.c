/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuCategoryControlVisibility ov002_021ea710_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define CompareScoreRecords ov002_021ebe98_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a2bdc;
extern s32 target_021a2c60;
extern u8 target_021a2b67;
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void SetMenuCategoryControlVisibility(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r1_4;
    s32 var_r1_5;
    s32 var_r1_6;
    s32 var_r1_7;
    s32 var_r1_8;
    s32 var_r7;

    if ((target_021a2c60 == 0) && ((s32) target_021a2bdc >= 2)) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0x573C, var_r1);
    if ((target_021a2c60 == 0) && ((s32) target_021a2bdc < 2)) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(arg0 + 0x58AC, var_r1_2);
    if (((target_021a2c60 == 0) || (target_021a2b67 != 0)) && (target_021a2bdc & 1)) {
        var_r1_3 = 1;
    } else {
        var_r1_3 = 0;
    }
    SetControlVisibility(arg0 + 0x5A1C, var_r1_3);
    if (((target_021a2c60 == 0) || (target_021a2b67 != 0)) && !(target_021a2bdc & 1)) {
        var_r1_4 = 1;
    } else {
        var_r1_4 = 0;
    }
    SetControlVisibility(arg0 + 0x5B8C, var_r1_4);
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x575C) << 0x1C) >> 0x1F) != 0) {
        var_r1_5 = 1;
    } else {
        var_r1_5 = 0;
    }
    SetControlVisibility(arg0 + 0x5CFC, var_r1_5);
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x58CC) << 0x1C) >> 0x1F) != 0) {
        var_r1_6 = 1;
    } else {
        var_r1_6 = 0;
    }
    SetControlVisibility(arg0 + 0x5E6C, var_r1_6);
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x5A3C) << 0x1C) >> 0x1F) != 0) {
        var_r1_7 = 1;
    } else {
        var_r1_7 = 0;
    }
    SetControlVisibility(arg0 + 0x5FDC, var_r1_7);
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x5BAC) << 0x1C) >> 0x1F) != 0) {
        var_r1_8 = 1;
    } else {
        var_r1_8 = 0;
    }
    SetControlVisibility(arg0 + 0x614C, var_r1_8);
    SetEntryAnimation(arg0 + 0x5CFC, target_021a2bdc & 1, 0);
    SetEntryAnimation(arg0 + 0x5E6C, target_021a2bdc & 1, 0);
    SetEntryAnimation(arg0 + 0x5FDC, ((s32) target_021a2bdc >> 1) & 1, 0);
    SetEntryAnimation(arg0 + 0x614C, ((s32) target_021a2bdc >> 1) & 1, 0);
    var_r7 = 7;
    do {
        SetEntryAnimation((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x4D2C)), 0, 0);
        var_r7 += 1;
    } while (var_r7 <= 0xA);
}

s32 CompareScoreRecords(void *arg0, void *arg1) {
    s32 temp_ip;
    s32 temp_r4;
    u16 temp_r0;
    u16 temp_r3;

    temp_r4 = (M2C_FIELD(arg0, s8 *, 0) * 0x64) + M2C_FIELD(arg0, s8 *, 1);
    temp_ip = (M2C_FIELD(arg1, s8 *, 0) * 0x64) + M2C_FIELD(arg1, s8 *, 1);
    temp_r3 = M2C_FIELD(arg0, u16 *, 2);
    temp_r0 = M2C_FIELD(arg1, u16 *, 2);
    if ((u32) temp_r3 < (u32) temp_r0) {
        return 1;
    }
    if ((u32) temp_r3 > (u32) temp_r0) {
        return -1;
    }
    if (temp_r4 < temp_ip) {
        return -1;
    }
    if (temp_r4 > temp_ip) {
        return 1;
    }
    return 0;
}

