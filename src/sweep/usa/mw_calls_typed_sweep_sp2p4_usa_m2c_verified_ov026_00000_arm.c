/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSceneActorsIfEnabled ov026_021eaef0_usa_m2c_verified_sweep_sp2p4_byte
#define ApplySpriteIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define ShowSceneActorsAndBackgrounds target_021ebcac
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
extern s32 ApplySpriteIfEnabled();
extern s32 SetControlVisibility();
extern s32 IsSceneEnabled();
extern s32 ShowSceneActorsAndBackgrounds();

void ShowSceneActorsIfEnabled(void *arg0) {
    s32 temp_r0;

    if (IsSceneEnabled() != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x43E58);
        switch (temp_r0) {
        case 2:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1CC);
            break;
        case 0:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1D4);
            break;
        case 1:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1DC);
            break;
        default:
            ApplySpriteIfEnabled((s32) (((void *)arg0) + 0x411C8), 0x1CC);
            break;
        }
    }
    ShowSceneActorsAndBackgrounds(arg0);
    SetControlVisibility(((void *)arg0) + 0x2704, 1);
    M2C_FIELD(arg0, s8 *, 0x43E5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x43E60) = 0;
}

