/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneWidgetMotion_ov022 ov022_021ea73c_usa_m2c_sweep_sp2p4_natural_o2p
#define StartWidgetMotionDefault target_0200d75c
#define SetControlVisibility target_0200ea20
#define ApplySpriteIfEnabled target_02005b84
#define UpdateAnimationTimer target_0200d814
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
M2C_UNK StartWidgetMotionDefault();
M2C_UNK UpdateAnimationTimer();
M2C_UNK SetControlVisibility();

void UpdateSceneWidgetMotion_ov022(void *arg0) {
    s32 var_r8;

    var_r8 = 0;
    M2C_FIELD(arg0, s32 *, 0x44448) = 0;
    M2C_FIELD(arg0, s32 *, 0x4444C) = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x43744)), 0);
        var_r8 += 1;
    } while (var_r8 < 4);
    M2C_FIELD(arg0, s16 *, 0x442EC) = 0;
    M2C_FIELD(arg0, s16 *, 0x442EE) = 0;
    UpdateAnimationTimer(arg0 + 0x442FC);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0U, 0xC, 0x140, 0x7F, 0);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0xBU, 0xC, 0x140, 0x7F, 1);
    StartWidgetMotionDefault(arg0 + 0x442FC, 0x1EU, 0xC, 0xB4, 0x7F, 1);
    M2C_FIELD(arg0, u8 *, 0x44304) = (u8) (M2C_FIELD(arg0, u8 *, 0x44304) & ~2);
    SetControlVisibility(arg0 + 0x442D8, 1);
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1B6);
}

