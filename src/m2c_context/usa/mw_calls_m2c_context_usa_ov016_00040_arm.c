/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollRange ov016_021e3fac_usa_context
#define SetScrollScale target_021e4034
/* NAMES END */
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


 SetScrollScale();

void SetScrollRange(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r2;

    M2C_FIELD(arg0, s32 *, 0xC6E8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xC6EC) = arg2;
    temp_r2 = M2C_FIELD(arg0, s32 *, 0xC6E8) - arg2;
    M2C_FIELD(arg0, s32 *, 0xC6F0) = (s32) ((s32) (temp_r2 + ((u32) (temp_r2 >> 2) >> 0x1D)) >> 3);
    SetScrollScale(arg0);
}

