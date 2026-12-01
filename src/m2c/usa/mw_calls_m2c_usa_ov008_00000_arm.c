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


 target_0202d760();
 target_0203566c();
 target_021df038();
 target_021dfc30();
extern M2C_UNK target_021a5d24;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c34;

void ov008_021ded34_usa_m2c(void) {
    target_021dfc30();
}

void ov008_021dec58_usa_m2c(void *arg0) {
    target_021a2c34 = 0;
    target_021a2bec = 0;
    target_021a2bf0 = 0;
    target_0203566c();
    target_0202d760(&target_021a5d24);
    target_021df038(arg0);
}

