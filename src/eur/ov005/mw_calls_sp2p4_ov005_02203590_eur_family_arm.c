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


 target_0200aa2c();
 target_0200d3d8();
 target_0200ea20();
 target_0202ca84_a1000();
extern M2C_UNK target_021a3a24_a1001;



void ov005_02203590_eur_family(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x29992) = 1;
    M2C_FIELD(arg0, s32 *, 0x299a0) = 3;
    if (M2C_FIELD(arg0, u8 *, 0x29990) == 0) {
        return;
    }
    target_0202ca84_a1000(&target_021a3a24_a1001);
}
