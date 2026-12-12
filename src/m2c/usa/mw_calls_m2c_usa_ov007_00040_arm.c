/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputePlaybackTempoStep ov007_021e40bc_usa_m2c
#define _s32_div_f target_020b3f68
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


u16 _s32_div_f();

void ComputePlaybackTempoStep(void *arg0) {
    s32 temp_r0;
    s32 var_r0;
    u8 temp_r1;

    temp_r1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x11FB0), u8 *, 0x101);
    if (temp_r1 == -1U) {
        var_r0 = 0x78;
    } else {
        var_r0 = (temp_r1 * 0xA) + 0x3C;
    }
    temp_r0 = (s32) _s32_div_f(var_r0 << 0xC, 0x78);
    M2C_FIELD(arg0, s32 *, 0xAF38) = temp_r0;
    M2C_FIELD(arg0, s32 *, 0xB0A8) = temp_r0;
}

