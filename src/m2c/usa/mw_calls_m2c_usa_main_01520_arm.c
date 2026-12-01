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


 target_02031da4();
 target_02031ebc();
 target_02095568();

void main_02031e70_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    target_02031da4((u8 *) ((arg3 * 0x114) + (arg0 + 7)), (u8 *) ((arg2 * 0x114) + (arg1 + 7)));
}

void main_02031fa4_usa_m2c(void) {
    target_02031ebc();
}

void main_020320d0_usa_m2c(void *arg0) {
    target_02095568(0, arg0, 0x3800);
}

void main_02032160_usa_m2c(void *arg0) {
    target_02095568(0, arg0, 0x3800);
}

