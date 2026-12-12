/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndResetGlobals ov015_021e0ddc_usa_m2c
#define FreeField10_021e0d88 ov015_021e0d88_usa_m2c
#define SetSpriteFrameFromBC_021e0d98 ov015_021e0d98_usa_m2c
#define CallReleasePreviewSceneResources ov015_021dede4_usa_m2c
#define SetSpriteAnimation target_02002288
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define ReleasePreviewSceneResources target_021dfa90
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


 SetSpriteAnimation();
 RequestSceneMode();
 SetSceneDirtyFlag();
 ReleasePreviewSceneResources();
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s8 target_020c0b54;

void ExitSceneAndResetGlobals(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x1C);
    target_021a2c90 = 0;
    target_021a2ca0 = 0;
    target_020c0b54 = 1;
}

void FreeField10_021e0d88(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void SetSpriteFrameFromBC_021e0d98(void *arg0, void *arg1) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg1, u8 *, 0xBC));
}

void CallReleasePreviewSceneResources(void) {
    ReleasePreviewSceneResources();
}

