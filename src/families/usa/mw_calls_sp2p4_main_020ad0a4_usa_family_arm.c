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


 target_02094b80();
 target_02094ec0();
 target_020acfdc_a1000();
 target_0209e740();
 target_020a2ee0();
 target_020a3554();
 target_020a4d0c();
 target_020a4d50();
 target_020a4fac();
 target_020a5190();
extern M2C_UNK target_020c7ffc;
extern M2C_UNK target_021d7b80;
extern M2C_UNK target_021dd620;
s16 target_0209f018();
s16 target_020a0a2c();
s32 target_02094b6c();
s32 target_0209ef90();
void target_020a35e8();



void main_020ad0a4_usa_family(void *arg0) {
    target_020acfdc_a1000(arg0, 0, 0xa);
}
