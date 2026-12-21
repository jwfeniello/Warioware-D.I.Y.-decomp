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
 target_020266d4();
 target_0203bee4_a1000();
 target_021f8284();
 target_021f8304();
 target_021f84b0();
 target_021f8c80();
 target_021fee74();
 target_021ffffc();
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern s8 target_021a2b5f;



void ov005_021fa6f8_eur_family(void *arg0) {
    target_0203bee4_a1000(M2C_FIELD(arg0, s32 *, 0x23758));
}
