/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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

struct Data_func_0205e744_arg2 {
    u32 field_0;
    u32 field_4;
    u8 field_8;
    u8 padding_9[255];
    u8 field_108;
    u8 padding_109[255];
    u32 field_208;
    u32 field_20c;
    u32 field_210;
};
struct Data_func_ov054_0221a338_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02253708;
s32 target_0205e744(u32 *, s32, struct Data_func_0205e744_arg2 *);
s32 target_0221a404(s32);

void ov054_0221a338_eur_m2c_records_members_sweep_sp2p4_natural(s32 arg0, struct Data_func_ov054_0221a338_arg1 *arg1) {
    struct Data_func_0205e744_arg2 sp0;
    s32 temp_r0;

    if (M2C_FIELD(M2C_FIELD(&target_02253708, void **, 0xC), M2C_UNK (**)(s32, u8, u8 *, s32), 0x34) == NULL) {
        return;
    }
    temp_r0 = target_0221a404((s32) arg1->field_0);
    if (temp_r0 == -1) {
        return;
    }
    target_0205e744((u32 *) arg0, (s32) arg1->field_8, &sp0);
    M2C_FIELD(M2C_FIELD(&target_02253708, void **, 0xC), M2C_UNK (**)(s32, u8, u8 *, s32), 0x34)(temp_r0, (u8) sp0.field_4, &sp0.field_108, M2C_FIELD(M2C_FIELD(&target_02253708, void **, 0xC), s32 *, 0x38));
}

