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
 target_0202c010();
extern M2C_UNK target_021a2d24;



s32 ov005_02203b4c_eur_family(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x293ec) == 0) && (((u32) (M2C_FIELD(arg0, u8 *, 0x29340) << 0x1C) >> 0x1F) == 0)) {
        return 1;
    }
    return 0;
}
