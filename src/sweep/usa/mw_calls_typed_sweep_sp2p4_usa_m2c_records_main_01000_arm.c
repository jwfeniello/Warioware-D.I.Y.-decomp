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

struct Data_func_02021ea0_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_func_02021eec_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_func_02021f44_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_func_02021ff4_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 target_020249b4(s32);
s32 target_02245634(void *, void *);
void target_02020b8c(s32);
void target_0224560c(void *);

void main_02021ea0_usa_m2c_records_sweep_sp2p4_natural(struct Data_func_02021ea0_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020b8c(0x7DC);
    }
    target_0224560c((void *) ((arg1 * 0xC) + arg0->field_31cc));
}

s32 main_02021eec_usa_m2c_records_sweep_sp2p4_natural(struct Data_func_02021eec_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020b8c(0x7F1);
    }
    if (target_020249b4((arg1 * 0xC) + arg0->field_31cc) & 1) {
        return 1;
    }
    return 0;
}

s32 main_02021f44_usa_m2c_records_sweep_sp2p4_natural(struct Data_func_02021f44_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020b8c(0x7F8);
    }
    if (target_020249b4((arg1 * 0xC) + arg0->field_31cc) & 2) {
        return 1;
    }
    return 0;
}

void main_02021ff4_usa_m2c_records_sweep_sp2p4_natural(struct Data_func_02021ff4_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020b8c(0x806);
    }
    target_02245634(M2C_FIELD(arg0, void **, 0x31C0), (void *) ((arg1 * 0xC) + arg0->field_31cc));
}

