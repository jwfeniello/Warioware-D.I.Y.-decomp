/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneWithArgs_021df354 ov028_021df354_usa_m2c
#define CallReleaseSceneBuffers ov028_021de97c_usa_m2c
#define MarkField10Dirty_021df500 ov028_021df500_usa_m2c
#define SetSceneDirtyFlag target_020022b0
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseSceneBuffers target_021df180
#define StartSceneFadeAndSetPos target_021df420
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


 SetSceneDirtyFlag();
 ActivateButtonAndPlaySound();
 ReleaseSceneBuffers();
 StartSceneFadeAndSetPos();

void InitSceneWithArgs_021df354(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    StartSceneFadeAndSetPos(arg0, arg1);
}

void CallReleaseSceneBuffers(void) {
    ReleaseSceneBuffers();
}

void MarkField10Dirty_021df500(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

