/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupAffineMode3 ov021_021eaa20_usa_m2c_sweep_sp2p4_byte
#define SetupAffineMode2 ov021_021eaac8_usa_m2c_sweep_sp2p4_byte
#define SetupAffineSceneControls ov021_021ecd9c_usa_m2c_sweep_sp2p4_natural
#define ApplySpriteIfEnabled target_02005b84
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ApplySpriteIfEnabled();
 SetSpriteAnimationIndex();
 SetControlVisibility();
 SetControlPositionAndRefresh();
 MoveWidgetToAbsolutePositionAlt();
 target_021ecd9c();
extern M2C_UNK target_020c94f4;
extern s32 target_020c0b70;
s32 _s32_div_f();

void SetupAffineMode3(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    ApplySpriteIfEnabled(((void *)arg0) + 0x411C8, 0x1C6);
    target_021ecd9c(arg0, 3);
}

void SetupAffineMode2(void *arg0) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(arg0, u16 *, 0x44C7C) = (u16) ((M2C_FIELD(arg0, u16 *, 0x44C7C) & ~0xC00) | 0x400);
    ApplySpriteIfEnabled(((void *)arg0) + 0x411C8, 0x1C7);
    target_021ecd9c(arg0, 2);
}

void SetupAffineSceneControls(void *arg0) {
    SetSpriteAnimationIndex(arg0 + 0x460F4);
    SetControlPositionAndRefresh(arg0 + 0x4602C, 0x180, 0x5A);
    SetControlVisibility(arg0 + 0x4602C, 1);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x4602C, 0x80, 0x5A, (u16) _s32_div_f(0xB40, target_020c0b70), 4);
    M2C_FIELD(arg0, u16 *, 0x46190) = (u16) ((M2C_FIELD(arg0, u16 *, 0x46190) & ~0xC00) | 0x400);
    M2C_FIELD(arg0, s8 *, 0x4619C) = 0;
}

