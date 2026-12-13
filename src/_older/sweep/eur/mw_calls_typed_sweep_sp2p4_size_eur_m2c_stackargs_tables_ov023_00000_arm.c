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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ca1f4;
extern M2C_UNK target_021a176c;
extern M2C_UNK target_021a17f8;
extern M2C_UNK target_021a1848;
extern M2C_UNK target_021ee464;
extern M2C_UNK target_021ee55c;
extern M2C_UNK target_021efadc;
s32 target_02007f50(s32);
u32 target_02007c4c(void *, void *, s32, s32, u32);
void target_02008ac8(s32, u32 *, s32, s32);
void target_0200904c(void *, s32, void *);

void ov023_021ea408_eur_m2c_stackargs_tables_sweep_sp2p4_array5_s(s32 arg0, s32 arg1) {
    u32 outgoing_0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 var_r4;
    s32 var_r5;

    if ((arg1 >= 0) && (arg1 <= 0xA000)) {
        temp_r0 = arg1 >> 0xC;
        var_r4 = temp_r0 - 1;
        if (var_r4 < 0) {
            var_r4 = 0;
        }
        var_r5 = temp_r0 - 6;
        if (var_r5 >= 4) {
            var_r5 = 3;
        }
        if (var_r4 >= 6) {
            M2C_FIELD(&target_020ca1f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020ca1f4, s32 *, 0x10) & ~4);
        } else {
            temp_r0_2 = (0xC * target_02007f50(0x14)) + (s32) &target_021a176c;
            outgoing_0 = 0x40;
            target_02007c4c((void *) temp_r0_2, &target_021efadc, 0, 0, outgoing_0);
            target_02008ac8(0x16, *(u32 *)((u8 *)&target_021ee55c + ((var_r4 * 4))), 0, 1);
            target_0200904c(&target_021a17f8, 0, (void *) ((var_r4 * 0x14) + (arg0 + 0x4269C)));
        }
        if (var_r5 >= 0) {
            temp_r0_3 = (0xC * target_02007f50(0x24)) + (s32) &target_021a176c;
            outgoing_0 = 0x40;
            target_02007c4c((void *) temp_r0_3, &target_021efadc, 0, 0, outgoing_0);
            target_02008ac8(0x26, *(u32 *)((u8 *)&target_021ee464 + ((var_r5 * 4))), 0, 1);
            target_0200904c(&target_021a1848, 0, (void *) ((var_r5 * 0x14) + (arg0 + 0x42714)));
        }
    }
}

