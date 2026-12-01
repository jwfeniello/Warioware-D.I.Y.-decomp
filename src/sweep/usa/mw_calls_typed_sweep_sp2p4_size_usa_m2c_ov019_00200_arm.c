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
 target_01ffd884();
 target_01ffd948();
 target_01ffdcbc();
 target_0200ea20();
s32 target_0202d690();
s32 target_021e389c();

void ov019_021f908c_usa_m2c_sweep_sp2p4_natural_s(void *arg0) {
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x2B730);
    var_r4 = 0;
    switch (temp_r0) {
    case 0x9:
        if (target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (arg0 + 0x2B7A0), 0xA, 3), 0, 1) == 0) {
            var_r4 = 1;
        }
        break;
    case 0x2D:
        if (target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (arg0 + 0x2B7A0), 0xF, 3), 0, 1) == 0) {
            var_r4 = 1;
        }
        break;
    case 0x33:
        if (target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (s32) (arg0 + 0x2B7A0), 0xC, 3), 0, 1) == 0) {
            var_r4 = 1;
        }
        break;
    }
    if (M2C_FIELD(arg0, u8 *, 0x2B82C) != 0) {
        target_0200ea20((void *) ((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x118) + (s32) (arg0 + 0x5ED20)), 1U);
        M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x118) + (s32) arg0), s32 *, 0x5ED2C) = 0;
        target_01ffd884(arg0 + 0x2B99C, M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s16 *, 0x2B82E), M2C_FIELD(arg0, s16 *, 0x2B830), (s32) M2C_FIELD(arg0, s16 *, 0x2B832), (s32) M2C_FIELD(arg0, s16 *, 0x2B834), var_r4);
        target_01ffd948(arg0 + 0x2B99C, M2C_FIELD(arg0, s32 *, 0x2B768));
        target_01ffdcbc(arg0 + 0x2B99C, M2C_FIELD(arg0, s32 *, 0x2B768), M2C_FIELD(arg0, s32 *, 0x2B7F4), 0);
    }
}

