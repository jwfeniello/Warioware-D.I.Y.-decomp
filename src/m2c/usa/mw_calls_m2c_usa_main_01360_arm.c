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


 target_0202d610();
 target_0202d79c();
 target_02095568();
extern M2C_UNK target_021cad24;

void main_0202d360_usa_m2c(void *arg0) {
    target_0202d79c(arg0, M2C_FIELD(&target_021cad24, s32 *, 0xB0C), 0);
}

void main_0202d760_usa_m2c(void *arg0) {
    target_02095568(0, arg0, 0x100);
}

void main_0202d684_usa_m2c(void) {
    target_0202d610();
}

