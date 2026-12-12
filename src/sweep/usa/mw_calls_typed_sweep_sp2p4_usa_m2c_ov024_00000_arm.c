/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneActorAnimation ov024_021eda70_usa_m2c_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotionDefault target_0200d75c
#define ApplySpriteIfEnabled target_02005b84
#define SetAnimationIfChanged target_0200aa6c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define GetSceneActorPositionIndex target_021ef6ec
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
 SetAnimationIfChanged();
 StartWidgetMotionDefault();
 UpdateAnimationTimer();
 SetControlVisibility();
s16 GetSceneActorPositionIndex();

void UpdateSceneActorAnimation(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x45BC4) = 0;
    M2C_FIELD(arg0, s8 *, 0x45BC8) = 0;
    SetAnimationIfChanged(arg0 + 0x43280, GetSceneActorPositionIndex(arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 5));
    M2C_FIELD(arg0, s16 *, 0x445EC) = 0;
    M2C_FIELD(arg0, s16 *, 0x445EE) = 0;
    UpdateAnimationTimer(arg0 + 0x445FC);
    StartWidgetMotionDefault(arg0 + 0x445FC, 0, 0x12, 0x130, 0x92, 0);
    StartWidgetMotionDefault(arg0 + 0x445FC, 0x2E, 0x12, 0x130, 0x92, 1);
    StartWidgetMotionDefault(arg0 + 0x445FC, 0x3C, 0x12, 0xBC, 0x92, 1);
    M2C_FIELD(arg0, u8 *, 0x44604) = (u8) (M2C_FIELD(arg0, u8 *, 0x44604) & ~2);
    SetControlVisibility(arg0 + 0x445D8, 1);
    SetSpriteAnimationIndex(arg0 + 0x45E04, 2);
    SetSpriteAnimationIndex(arg0 + 0x460E4, 7);
    SetSpriteAnimationIndex(arg0 + 0x46254, 9);
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x202);
}

