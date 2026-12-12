/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScenePanelControlsVisibility ov024_021ef05c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void SetControlVisibility(void *, s32);

void SetScenePanelControlsVisibility(void *arg0) {
    s32 var_r7;

    SetControlVisibility(arg0 + 0x43048, 1);
    if (M2C_FIELD(arg0, s16 *, 0x42EA8) == 0xD) {
        SetControlVisibility(arg0 + 0x42D68, 0);
        if (M2C_FIELD(arg0, s16 *, 0x43018) == 0xD) {
            SetControlVisibility(arg0 + 0x42ED8, 0);
            return;
        }
        SetControlVisibility(arg0 + 0x42ED8, 1);
        return;
    }
    var_r7 = 0;
    do {
        SetControlVisibility((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x42D68)), 1);
        var_r7 += 1;
    } while (var_r7 < 3);
}

