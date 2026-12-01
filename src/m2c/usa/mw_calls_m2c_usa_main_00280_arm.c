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


 target_02008e38();
 target_020b5f70();
void * target_02008c44();
void target_02008c18();

void main_02008e20_usa_m2c(void *arg0, u16 arg1) {
    target_02008e38(arg0, 0, arg1, M2C_FIELD(arg0, u16 *, 8));
}

s32 main_02009ae8_usa_m2c(s32 arg0) {
    target_020b5f70(arg0, 8, 0x14, target_02008c18, target_02008c44);
    return arg0;
}

