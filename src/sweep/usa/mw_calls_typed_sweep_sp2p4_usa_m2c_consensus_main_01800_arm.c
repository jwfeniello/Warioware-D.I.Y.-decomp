/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateKeyboardPageArrows main_0203fe00_usa_m2c_consensus_sweep_sp2p4_natural
#define GetAbsoluteX target_0200eed4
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s16 GetAbsoluteX(void *);
void SetControlVisibility(void *, s32);

void UpdateKeyboardPageArrows(void *arg0) {
    s32 var_r1;
    s32 var_r1_2;

    if (GetAbsoluteX(arg0 + 0x8804) != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility(arg0 + 0x9254, var_r1);
    if (((M2C_FIELD(arg0, s32 *, 0x9998) - 1) * -0xD8) != GetAbsoluteX(arg0 + 0x8804)) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(arg0 + 0x93C4, var_r1_2);
}

