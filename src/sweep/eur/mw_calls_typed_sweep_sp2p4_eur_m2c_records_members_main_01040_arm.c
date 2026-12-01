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

struct Data_func_0202473c_arg2 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[124];
    u32 * field_80;
    u8 padding_84[8];
    s32 field_8c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void target_02020c68(s32);

void main_0202473c_eur_m2c_records_members_sweep_sp2p4_natural(s32 arg0, s32 arg1, struct Data_func_0202473c_arg2 *arg2) {
    if (arg2->field_80 == NULL) {
        target_02020c68(0x16ED);
    }
    if ((arg0 < 0) || (arg0 >= (s32) arg2->field_8c)) {
        target_02020c68(0x16EE);
    }
    if ((arg1 < 0) || (arg1 >= (s32) arg2->field_8c)) {
        target_02020c68(0x16EF);
    }
    if (arg0 != arg2->field_80[arg0]) {
        target_02020c68(0x16F2);
    }
    arg2->field_80[arg0] = (u32) arg1;
    arg2->field_2 = 1;
    arg2->field_3 = 1;
}

