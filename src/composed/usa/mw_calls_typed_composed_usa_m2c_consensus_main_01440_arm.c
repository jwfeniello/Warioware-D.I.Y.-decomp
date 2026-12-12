/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameRuleEntries main_02030054_usa_m2c_consensus_composed
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CopyRuleEntries target_0202f5a8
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
s32 IsObjectSlotUsed();
s32 IsObjectRuleSlotUsed();
void CopyRuleEntries();

s32 CopyMicrogameRuleEntries(s32 *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_ip;

    if (arg1 == NULL) {
        return 0;
    }
    if ((arg2 < 0) || (arg2 >= 0xF)) {
        return 0;
    }
    if ((arg3 < 0) || (arg3 >= 0xF)) {
        return 0;
    }
    if ((arg4 < 0) || (arg4 >= 6)) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg2) == 0) {
        return 0;
    }
    if (IsObjectSlotUsed((s32) arg0, arg3) == 0) {
        return 0;
    }
    if (IsObjectRuleSlotUsed(arg1, arg2, arg4) == 0) {
        return 0;
    }
    CopyRuleEntries((arg3 * 0x2D0) + (s32) (((void *)arg0) + 0xBB89) + (arg4 * 0x78), (arg2 * 0x2D0) + (s32) (((void *)arg1) + 0xBB89) + (arg4 * 0x78));
    return 1;
}

