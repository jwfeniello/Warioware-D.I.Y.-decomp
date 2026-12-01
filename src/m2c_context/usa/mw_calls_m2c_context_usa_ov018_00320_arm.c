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


 target_021f8fe4();
 target_021f92bc();

void ov018_021f8fc0_usa_context(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x350C) = (u8) M2C_FIELD(arg0, u8 *, 0xFC8);
    target_021f8fe4(arg0);
}

void ov018_021f9294_usa_context(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x350E) = (u8) M2C_FIELD(arg0, u8 *, 0x1D90);
    target_021f92bc(arg0);
}

