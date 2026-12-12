/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define OS_InitTick target_02094564
#define OS_InitAlarm target_02094790
#define ClearWords0And8 target_020947e0
#define GetGlobalU16_021d49b4 target_020945dc
#define GetGlobalU16_021d49c4 target_020947d0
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


 target_02085a54();
 target_020870dc();
 OS_InitTick();
 OS_InitAlarm();
 ClearWords0And8();
 SetIrqDisableBit();
extern s32 GetGlobalU16_021d49b4();
extern s32 GetGlobalU16_021d49c4();
extern s32 DisableIrq();
extern s32 target_021cf50c;

s32 main_02084c08_usa_context(void) {
    s32 temp_r0;

    temp_r0 = DisableIrq();
    if (target_021cf50c == 0) {
        SetIrqDisableBit(temp_r0);
        return 1;
    }
    if (M2C_FIELD(target_021cf50c, s32 *, 0x2260) != 1) {
        SetIrqDisableBit(temp_r0);
        return 1;
    }
    target_021cf50c = 0;
    SetIrqDisableBit(temp_r0);
    return 0;
}

s32 main_02084af0_usa_context(s32 arg0, u32 arg1) {
    s32 temp_r0;

    temp_r0 = DisableIrq();
    if (target_021cf50c != 0) {
        SetIrqDisableBit(temp_r0);
        return 1;
    }
    if (arg0 == 0) {
        SetIrqDisableBit(temp_r0);
        return 1;
    }
    if (arg0 & 0x1F) {
        SetIrqDisableBit(temp_r0);
        return 1;
    }
    if (arg1 < 0x2300U) {
        SetIrqDisableBit(temp_r0);
        return 6;
    }
    target_021cf50c = arg0;
    M2C_FIELD(arg0, s32 *, 0x2260) = 1;
    M2C_FIELD(target_021cf50c, s16 *, 0x2280) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x2268) = 0;
    M2C_FIELD(target_021cf50c, s8 *, 0x226A) = 0;
    M2C_FIELD(target_021cf50c, s8 *, 0x226B) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x2282) = 0;
    M2C_FIELD(target_021cf50c, s16 *, 0x22F8) = 0;
    target_02085a54();
    target_020870dc();
    if (GetGlobalU16_021d49b4() == 0) {
        OS_InitTick();
    }
    if (GetGlobalU16_021d49c4() == 0) {
        OS_InitAlarm();
    }
    ClearWords0And8(target_021cf50c + 0x22CC);
    SetIrqDisableBit(temp_r0);
    return 0;
}

