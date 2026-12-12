/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlagChannelEventMatch main_0201eef0_usa_m2c
#define FitsChannelPacketSize main_0201f358_usa_m2c
#define IsMatchingScanResult main_0201f390_usa_m2c
#define GetChannelSlotState main_0201f214_usa_m2c
#define MemCopyWrapper target_0201856c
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

void FlagChannelEventMatch(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0x23BC) == 0) {
        return;
    }
    if ((arg1 != 0xB) && (arg1 != M2C_FIELD(arg0, s32 *, 0x237C))) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x23BD) = 1;
}

s32 FitsChannelPacketSize(s32 arg0, s32 arg1, s32 arg2) {
    if ((s32) ((arg2 * (((arg1 + 0x20) * 4) + 0x70)) + (((arg0 + 0x26) * 4) + 0x14A)) <= 0x15E0) {
        return 1;
    }
    return 0;
}

s32 IsMatchingScanResult(void *arg0, void *arg1, u32 arg2) {
    s32 var_r2;

    if ((arg2 >= 0x10U) && (M2C_FIELD(arg1, u16 *, 0) == 1)) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    if ((var_r2 == 0) || (M2C_FIELD(arg1, s32 *, 4) != M2C_FIELD(arg0, s32 *, 0x20))) {
        return 0;
    }
    return 1;
}

u8 GetChannelSlotState(s32 arg0, u32 arg1) {
    if (arg1 >= 0x10U) {
        MemCopyWrapper(0x1C6C);
    }
    return M2C_FIELD(((arg1 * 0x23) + arg0), u8 *, 0x17CA);
}

