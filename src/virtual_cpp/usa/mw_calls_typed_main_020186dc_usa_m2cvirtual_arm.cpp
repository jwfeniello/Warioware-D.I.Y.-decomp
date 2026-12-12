/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelRequest main_020186dc_usa_m2cvirtual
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

struct Data_ResetChannelRequest_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct MethodTable2 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual M2C_UNK invoke(...);
};
extern "C" void MemCopyWrapper(s32);

extern "C" void ResetChannelRequest(struct Data_ResetChannelRequest_arg0 *arg0) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = arg0->field_4;
    var_r1 = 1;
    if ((temp_r0 != 1) && (temp_r0 != 2)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        MemCopyWrapper(0x1ED);
    }
    ((MethodTable2 *)(arg0))->invoke();
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 0x21) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    arg0->field_4 = 0;
}

