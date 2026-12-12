/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessChannelOwnerClose main_0201cce4_usa_arithmetic
#define QueueChannelEventRecord target_0201bd80
#define ConsumePendingFlag target_02018c2c
#define CloseChannelSlotsForOwner target_02019e10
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


M2C_UNK CloseChannelSlotsForOwner();
M2C_UNK QueueChannelEventRecord();
s32 ConsumePendingFlag();

void ProcessChannelOwnerClose(void *arg0) {
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r6;
    s32 var_r8;
    void *temp_r7_2;

    var_r8 = 0;
    do {
        temp_r6 = var_r8 * 0x5C;
        if (ConsumePendingFlag((arg0 + 0x994) + temp_r6) != 0) {
            QueueChannelEventRecord(arg0, (arg0 + 0x994) + temp_r6);
        }
        var_r8 += 1;
    } while (var_r8 < 0x10);
    var_r6 = 0;
    do {
        temp_r7_2 = M2C_FIELD((arg0 + (var_r6 * 4)), void **, 0x16D4);
        if (temp_r7_2 != NULL) {
            if (M2C_FIELD(temp_r7_2, s32 *, 0x24) & (1 << M2C_FIELD(temp_r7_2, s32 *, 0x2C))) {
                CloseChannelSlotsForOwner(arg0, temp_r7_2);
            } else if (ConsumePendingFlag(temp_r7_2) != 0) {
                QueueChannelEventRecord(arg0, temp_r7_2);
            }
        }
        var_r6 += 1;
    } while (var_r6 < 0x10);
}

