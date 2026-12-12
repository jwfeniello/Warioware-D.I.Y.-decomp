/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneSpriteVisibility ov021_021eb490_usa_m2c_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define SetupAffineSceneControls target_021ecd9c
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
M2C_UNK ApplySpriteIfEnabled();
M2C_UNK SetControlVisibility();
extern M2C_UNK target_020c94f4;
void SetupAffineSceneControls();

void UpdateSceneSpriteVisibility(void *arg0) {
    s32 var_r8;

    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    SetupAffineSceneControls(arg0, 4);
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1C1);
    var_r8 = 0;
    M2C_FIELD(arg0, s8 *, 0x4619D) = 0;
    do {
        SetControlVisibility((var_r8 * 0x170) + (s32) (arg0 + 0x43138), 0);
        var_r8 += 1;
    } while (var_r8 < 3);
    SetControlVisibility((s32) (arg0 + 0x44B18), 0);
    SetControlVisibility((s32) (arg0 + 0x2704), 1);
}

