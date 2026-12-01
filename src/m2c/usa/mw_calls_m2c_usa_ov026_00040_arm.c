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


 target_0200aa2c();
 target_020263b8();
extern s32 target_021a2c38;
s32 target_0202645c();

void ov026_021ec804_usa_m2c(s32 arg0) {
    if (target_021a2c38 != 7) {
        return;
    }
    target_020263b8();
    target_0200aa2c(arg0 + 0x43DAC, (s16) (0x1D - target_0202645c()));
}

