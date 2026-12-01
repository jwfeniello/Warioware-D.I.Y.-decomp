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


 target_0200136c();
 target_02008e20();
 target_02009380();
 target_02037970();
 target_02038c68();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02206ca4;
extern M2C_UNK target_02206de4;
u32 target_0203135c();

void ov017_021fe378_usa_m2c(M2C_UNK arg0) {
    target_0200136c(&target_02206ca4);
    target_02009380(&target_021a0ad0, &target_02206de4, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02037970(&target_021a0ad0, 0x17, 6, target_0203135c(M2C_FIELD(&target_021cad24, s32 *, 0xB2C)), 3, 0xF);
    target_02038c68(arg0);
}

