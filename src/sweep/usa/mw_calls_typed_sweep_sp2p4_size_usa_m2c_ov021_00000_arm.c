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
 target_02005ba4();
 target_0200aa2c();
 target_0200ea20();
 target_021e42ec();
extern s32 target_020c0b70;
extern s32 target_021a2c44;
s32 target_020b3f68();

void ov021_021e9a68_usa_m2c_sweep_sp2p4_natural_s(void *arg0) {
    s32 var_r1;
    s32 var_r4;
    s32 var_r8;

    var_r8 = 0;
    do {
        target_0200ea20((var_r8 * 0x170) + (arg0 + 0x43138), 1);
        var_r8 += 1;
    } while (var_r8 < 3);
    var_r4 = 0;
    do {
        if (var_r4 < (s32) target_021a2c44) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        target_0200ea20((var_r4 * 0x170) + (arg0 + 0x43588), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
    target_0200aa2c(arg0 + 0x44BE0, 7);
    target_0200ea20(arg0 + 0x44B18, 1);
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) (M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00);
    M2C_FIELD(arg0, s32 *, 0x44C14) = target_020b3f68(target_020c0b70 << 0xC, 0x78);
    target_02005ba4(arg0 + 0x42890, 0x24A);
    target_021e42ec(arg0, arg0 + 0x42890);
}

