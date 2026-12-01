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


 target_0200289c();
 target_02002ac0();
extern M2C_UNK target_020c88a4;
s32 target_02008ac0();

void main_020085d4_usa_m2c(s32 arg0, s32 arg1, M2C_UNK arg2) {
    if (arg0 & 0x10) {
        if (arg0 & 4) {
            target_0200289c(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x28), 0, arg2, 0x20);
        }
        if (arg0 & 8) {
            target_0200289c(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x24), 0, arg2, 0x20);
        }
    }
    if (arg0 & 0x20) {
        if (arg0 & 4) {
            target_0200289c(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x18), 0, arg2, 0x20);
        }
        if (arg0 & 8) {
            target_0200289c(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x14), 0, arg2, 0x20);
        }
    }
}

void main_020084d0_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 & 0x10) {
        if (arg0 & 4) {
            target_02002ac0(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x28), 0, arg2, 1);
        }
        if (arg0 & 8) {
            target_02002ac0(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x24), 0, arg2, 1);
        }
    }
    if (arg0 & 0x20) {
        if (arg0 & 4) {
            target_02002ac0(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x18), 0, arg2, 1);
        }
        if (arg0 & 8) {
            target_02002ac0(&target_020c88a4, arg1 + target_02008ac0(arg0 & ~0x14), 0, arg2, 1);
        }
    }
}

