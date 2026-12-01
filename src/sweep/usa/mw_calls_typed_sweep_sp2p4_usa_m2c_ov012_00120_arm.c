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
 target_0200ea20();
 target_0200ef78();
 target_0200f144();
 target_02011960();
 target_02017330();
extern M2C_UNK target_021a2760;
extern s32 target_021a2bd4;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
s32 target_0200c3cc();

void ov012_021e9280_usa_m2c_sweep_sp2p4_natural(void *arg0, s32 arg1) {
    s32 var_r1;

    if (arg1 != 0) {
        target_0200ef78(arg0 + 0x17C54, (target_021a2ca4 * 0x170) + (arg0 + 0x17974));
    } else {
        target_0200f144(arg0 + 0x17C54, (target_021a2ca4 * 0x170) + (arg0 + 0x17974), 8, 4);
    }
    target_02011960(arg0 + 0x17C54, target_021a2ca4, 0);
    if (target_021a2ca4 == 1) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20(arg0 + 0x1DBB4, var_r1);
}

void ov012_021e9b10_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    s16 temp_r0;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r0) {
    default:
        break;
    case 0:
        if (target_021a2ca8 != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        M2C_FIELD(arg0, s32 *, 0x2324) = target_0200c3cc(&target_021a2760, var_r0 + 0xB0005);
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x2324) = target_0200c3cc(&target_021a2760, 0xB0009);
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x2324) = target_0200c3cc(&target_021a2760, target_021a2ca4 + 0xB0000);
        break;
    case 3:
        M2C_FIELD(arg0, s32 *, 0x2324) = target_0200c3cc(&target_021a2760, target_021a2bd4 + 0xB0007);
        break;
    }
    target_02017330(((void *)arg0) + 0x22E4);
    M2C_FIELD(arg0, s8 *, 0x2334) = 1;
}

