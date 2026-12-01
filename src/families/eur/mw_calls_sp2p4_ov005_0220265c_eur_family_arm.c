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


 target_020263b8();
 target_02026438();
 target_02026594();
 target_020265b0();
 target_02026604();
 target_0202d8d8();
 target_020956d8();
 target_021de888();
 target_021eff84();
 target_02201504();
 target_022015f0();
extern M2C_UNK target_021a2d80;
extern M2C_UNK target_021a2dc0;
extern M2C_UNK target_021a2dcc;
extern M2C_UNK target_021a3024;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02206320_a1000;
extern u8 *target_021a2b90;
s32 target_0202d95c();
s32 target_0202d9d4();
s32 target_0202da58();
s32 target_02202904();



s32 ov005_0220265c_eur_family(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x3ab30), u8 *, 0x12) = (u8) M2C_FIELD(&target_02206320_a1000, u8 *, 1);
    return 1;
}
