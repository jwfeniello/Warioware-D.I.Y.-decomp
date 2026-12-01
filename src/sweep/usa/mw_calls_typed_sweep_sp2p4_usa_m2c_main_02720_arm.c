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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_0206b974();
s32 target_0206dfc4();
s32 target_0206e0b8();

s32 main_0206e270_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK *arg1, M2C_UNK *arg2, s32 arg3) {
    s32 sp0;

    if (target_0206dfc4(arg0, 3, arg3 + 0x27 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44), &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    target_0206b974(((void *)arg0) + 0x50, arg1, 0x20);
    target_0206b974(((void *)arg0) + 0x50, arg2, arg3);
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0206e358_usa_m2c_sweep_sp2p4_byte(void *arg0, M2C_UNK *arg1, s32 arg2) {
    s32 sp0;

    if (target_0206dfc4(arg0, 5, arg2 + 7 + M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x44), &sp0) == 0) {
        return 0;
    }
    if (sp0 != 0) {
        return 1;
    }
    target_0206b974(((void *)arg0) + 0x50, arg1, arg2);
    if (target_0206e0b8(arg0) != 0) {
        return 1;
    }
    return 0;
}

