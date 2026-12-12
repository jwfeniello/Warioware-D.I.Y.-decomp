/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelEntryAckBits main_0201c868_usa_m2cvirtual
#define ComputeChannelMask target_0201c684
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

struct Data_ComputeChannelMask_arg0 {
    u8 padding_0[4];
    u8 field_4;
};
struct Data_MarkChannelEntryAckBits_arg1 {
    u8 padding_0[24];
    u32 field_18;
};
struct MethodTable4 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual M2C_UNK invoke(...);
};
extern "C" s32 ComputeChannelMask(struct Data_ComputeChannelMask_arg0 *, s32, s32);

extern "C" void MarkChannelEntryAckBits(void *arg0, struct Data_MarkChannelEntryAckBits_arg1 *arg1, s32 arg2, s32 arg3) {
    if (arg3 != arg1->field_18) {
        return;
    }
    if (((MethodTable4 *)(arg1))->invoke() == 0) {
        M2C_FIELD(arg1, s32 *, 0x3C) = (s32) (M2C_FIELD(arg1, s32 *, 0x3C) | arg2);
        if (!(~M2C_FIELD(arg1, s32 *, 0x3C) & ComputeChannelMask((struct Data_ComputeChannelMask_arg0 *) arg0, M2C_FIELD(arg1, s32 *, 0x34), M2C_FIELD(arg1, s32 *, 0x24)))) {
            M2C_FIELD(arg1, s8 *, 0x20) = 1;
        }
        return;
    }
    arg1->field_18 += 1;
    M2C_FIELD(arg1, s32 *, 0x14) = 0;
}

