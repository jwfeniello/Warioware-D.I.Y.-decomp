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


 target_020ab084();
extern M2C_UNK target_020c20fc;
extern M2C_UNK target_020c2104;
extern M2C_UNK target_021a2760;
s32 target_0200b4f0();
s32 target_0200c3cc();

void main_02042e48_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, s32 arg2) {
    if (target_0200b4f0(arg1) > 1) {
        target_020ab084(arg0, &target_020c20fc, arg1, target_0200c3cc(&target_021a2760, arg2 + 0x11));
        return;
    }
    target_020ab084(arg0, &target_020c2104, arg1, target_0200c3cc(&target_021a2760, arg2 + 0x11));
}

