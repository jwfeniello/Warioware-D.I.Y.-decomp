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
M2C_UNK target_0202d760();
M2C_UNK target_0202d8d8();
extern s32 target_0202a5a0();
s32 target_0202a350();
s32 target_0202da58();
void target_0202b670();

void main_0202b44c_usa_m2c_sweep_sp2p4_natural_o2p(s32 arg0, s32 arg1) {
    s32 *temp_r4;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r0;
    void *temp_r1;

    var_r7 = 0;
    do {
        temp_r4 = arg0 + 0x23004 + (var_r7 << 8);
        target_0202d760(temp_r4);
        target_0202b670(arg0, temp_r4, arg1, 0U, var_r7, target_0202a350(arg0, arg1, 0U, var_r7), 1, 0x100, 0, arg0);
        target_0202d8d8(temp_r4);
        target_0202da58(temp_r4);
        var_r8 = 0;
loop_2:
        temp_r0 = target_0202a5a0(arg0, arg1, var_r7, var_r8);
        temp_r1 = arg0 + (var_r7 << 8) + (var_r8 * 2) + 0x23000;
        var_r8 += 1;
        M2C_FIELD(temp_r1, u16 *, 0xB4) = temp_r0;
        if (var_r8 < 0xC) {
            goto loop_2;
        }
        var_r7 += 1;
    } while (var_r7 < 0x5B);
}

