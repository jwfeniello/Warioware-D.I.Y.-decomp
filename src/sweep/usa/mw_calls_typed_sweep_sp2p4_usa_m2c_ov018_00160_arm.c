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
 target_0200f084();
 target_02037bd4();
 target_02037cf8();
 target_021f4584();
extern u8 *target_021a2c1c;
s32 target_021f78e4();
s32 target_021f7a04();

void ov018_021ef248_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    if (target_021f7a04() == 0) {
        return;
    }
    target_021f4584(arg0);
    if (target_021f78e4(arg0) != 0) {
        target_02037bd4(arg0, arg1, 0, 3, 0);
        target_02037cf8(arg0, arg1, 1, 0);
        *target_021a2c1c = 0;
        target_0200ea20(((void *)arg0) + 0xDA14, 1);
        target_0200ea20(((void *)arg0) + 0xDB84, 0);
        target_0200f084(((void *)arg0) + 0xD5C4, 0xA2, -0x15, 8, 4);
    } else {
        target_02037bd4(arg0, arg1, 0, 1, 0);
        target_02037cf8(arg0, arg1, 0, 0);
        *target_021a2c1c = 1;
        target_0200ea20(((void *)arg0) + 0xDA14, 0);
        target_0200ea20(((void *)arg0) + 0xDB84, 1);
        target_0200f084(((void *)arg0) + 0xD5C4, 0xA2, 0xB, 8, 4);
    }
    M2C_FIELD(arg0, s32 *, 0x1C5E8) = target_021f78e4(arg0);
}

