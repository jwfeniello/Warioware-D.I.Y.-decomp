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


 target_02037bd4();

void ov004_021e7b54_usa_context(void *arg0, void *arg1) {
    target_02037bd4((s32) arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 0, 0);
}

void ov004_021e7a94_usa_context(void *arg0, void *arg1) {
    target_02037bd4((s32) arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 0, 0);
}

