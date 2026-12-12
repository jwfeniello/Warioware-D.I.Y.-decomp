/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneScrollOffset_021ef5f8 ov024_021ef5f8_usa_m2c_records_members_sweep_sp2p4_natural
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

struct Data_func_ov024_021ef5f8_arg0 {
    u8 padding_0[280392];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c94f4;

void UpdateSceneScrollOffset_021ef5f8(struct Data_func_ov024_021ef5f8_arg0 *arg0, s32 arg1) {
    s32 temp_r2;

    if (arg1 != 0) {
        temp_r2 = arg0->field_44748;
        if (temp_r2 >= 0x200000) {
            arg0->field_44748 = temp_r2 - 0x200000;
            arg0->field_4474c -= 0x200000;
            arg0->field_44750 -= 0x200000;
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0x100 - ((s32) arg0->field_44748 >> 0xC));
        M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = (s32) (0 - ((s32) arg0->field_44748 >> 0xC));
        return;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = 0;
}

