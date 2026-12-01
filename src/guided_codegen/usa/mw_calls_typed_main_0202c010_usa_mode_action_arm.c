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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_0200754c();
 target_02007580();
 target_020076b4();
 target_0202b670();
 target_0202c4e0();
 target_0202c600();
 target_0202d760();
 target_0202d8d8();
 target_0202da58();
 target_020308a0();
 target_02032028();
 target_020321e4();
 target_02093140();
 target_020934dc();
 target_02098dc0();
 target_02098dfc();
 target_02098ebc();
 target_02098f04();
 target_02098f14();
 target_02098f24();
extern M2C_UNK target_0202d360;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a33e0;
extern M2C_UNK target_021a33ec;
extern M2C_UNK target_021cad24;
extern s32 target_0202a5a0();
s32 target_02007558();
s32 target_0202a350();
s32 target_0202c4b0();
s32 target_02093410();
s32 target_02098d78();

void main_0202c010_usa_mode_action(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28B18);
switch(temp_r1){case 1:target_02098ebc(arg0 + 0x28B58);return;case 2:target_0200754c(&target_0219f920);return;case 3:break;}}
