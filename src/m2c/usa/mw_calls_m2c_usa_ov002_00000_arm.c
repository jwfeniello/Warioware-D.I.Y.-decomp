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


 target_0200f084();
 target_021e66b0();
 target_021e7f88();
extern s32 target_021a2be0;

void ov002_021e007c_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x17BE0, 0, -0x20, 8, 4);
}

s32 ov002_021de4e0_usa_m2c(s32 arg0) {
    if ((arg0 >= 0) && (arg0 <= 8)) {
        return 1;
    }
    return 0;
}

void ov002_021e20d4_usa_m2c(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2be0 == temp_r1) {
        return;
    }
    target_021e7f88(arg0, temp_r1, 0);
    target_021e66b0(arg0, arg1, 0);
}

void ov002_021e00a4_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x17BE0, 0, 0, 8, 4);
}

