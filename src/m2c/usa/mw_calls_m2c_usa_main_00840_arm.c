/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsChannelIdle main_0201dc28_usa_m2c
#define HasTransferChannelResult main_0201dc60_usa_m2c
#define CallUpdateChannelState main_0201dc48_usa_m2c
#define HasTransferField0C main_0201daf4_usa_m2c
#define IsChannelCounterAbove60 main_0201df68_usa_m2c
#define MemCopyWrapper target_0201856c
#define UpdateChannelState target_0201e4dc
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


 MemCopyWrapper();
 UpdateChannelState();

s32 IsChannelIdle(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x23BF) == 0) && (M2C_FIELD(arg0, s32 *, 0x2378) == 0)) {
        return 1;
    }
    return 0;
}

s32 HasTransferChannelResult(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x23CC) != 0) {
        return 1;
    }
    return 0;
}

void CallUpdateChannelState(void) {
    UpdateChannelState();
}

s32 HasTransferField0C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
        return 1;
    }
    return 0;
}

s32 IsChannelCounterAbove60(s32 arg0, u32 arg1) {
    if (arg1 >= 4U) {
        MemCopyWrapper(0x16AD);
    }
    if ((u32) M2C_FIELD(((arg1 * 0xC4) + arg0), u16 *, 0x1D54) > 0x3CU) {
        return 1;
    }
    return 0;
}

