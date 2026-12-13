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
M2C_UNK target_0200aacc();
M2C_UNK target_0200eafc();
M2C_UNK target_0208cf8c();
M2C_UNK target_0208cff4();
M2C_UNK target_0208d014();
M2C_UNK target_0208f61c();
extern M2C_UNK target_0219fd10;
extern M2C_UNK target_021ffc70;
extern M2C_UNK target_021ffc78;
extern void *target_021a391c;
s16 target_020b4b8c();
u32 target_021f8598();

void ov018_021f4fe0_eur_m2c_tables_sweep_sp2p4_array2_s(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r4;
    s32 var_r0;
    u32 temp_r0;

    if (M2C_FIELD(&target_0219fd10, u8 *, 0xD0) != 0) {
        temp_r4 = (arg1 * 0x114) + (s32) (target_021a391c + 7);
        target_0208f61c(arg0 + 0x2598, arg2, -1, -1, 6, (M2C_FIELD(temp_r4, u8 *, 0x10E) * 0xE) + arg3);
        target_0208cf8c(arg0 + 0x2598, ((u8 *)&target_021ffc78)[M2C_FIELD(temp_r4, u8 *, 0x104)]);
        target_0208cff4(arg0 + 0x2598, 0xFFFF, ((s8 *)&target_021ffc70)[M2C_FIELD(temp_r4, u8 *, 0x109)]);
        temp_r0 = target_021f8598(arg0);
        if (temp_r0 == -1U) {
            var_r0 = 0x78;
        } else {
            var_r0 = (temp_r0 * 0xA) + 0x3C;
        }
        target_0208d014(arg0 + 0x2598, (u16) target_020b4b8c(var_r0 << 8, 0x78));
        target_0200eafc(arg0 + 0xE424, 1);
        target_0200aacc(arg0 + 0xE4EC, 0x14E);
    }
}

