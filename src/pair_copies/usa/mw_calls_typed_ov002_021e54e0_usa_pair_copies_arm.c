/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickMenuEntryBadgeDelay ov002_021e54e0_usa_pair_copies
#define RefreshMenuStatPanel target_021eae70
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

struct Data_func_ov002_021e54e0_arg0 {
    u8 padding_0[187474];
    u8 field_2dc52;
    u8 padding_2dc53[33];
    u32 field_2dc74;
};
struct Data_func_ov002_021e54e0_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
};
struct Data_func_ov002_021eae70_arg0 {
    u8 padding_0[69848];
    u32 field_110d8;
    u32 field_110dc;
    u8 padding_110e0[117618];
    u8 field_2dc52;
    u8 field_2dc53;
};
extern M2C_UNK target_020bfc00;
typedef struct { u32 first, second; } RecoveredPair;
void RefreshMenuStatPanel(struct Data_func_ov002_021eae70_arg0 *, s32);

void TickMenuEntryBadgeDelay(struct Data_func_ov002_021e54e0_arg0 *arg0, struct Data_func_ov002_021e54e0_arg1 *arg1) {
    u32 temp_r3;
    u8 temp_r3_2;

    temp_r3 = arg0->field_2dc74;
    if (temp_r3 != 0) {
        arg0->field_2dc74 = temp_r3 - 1;
        return;
    }
    temp_r3_2 = arg0->field_2dc52 | 0x40;
    arg0->field_2dc52 = temp_r3_2;
    if (((u32) (temp_r3_2 << 0x18) >> 0x1F) == 0) {
        RefreshMenuStatPanel((struct Data_func_ov002_021eae70_arg0 *) arg0, 1);
    }
    *(RecoveredPair *)&arg1->field_5c = *(const RecoveredPair *)&target_020bfc00;
}

