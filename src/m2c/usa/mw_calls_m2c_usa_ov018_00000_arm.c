/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_021de4e0 ov018_021de4e0_usa_m2c
#define FadeInScreen_021e2604 ov018_021e2604_usa_m2c
#define ResetMusicSceneGlobalsAndInit ov018_021e145c_usa_m2c
#define CallReleaseSoundEditorResources_021e47a4 ov018_021e24d8_usa_m2c
#define ResetSpriteAt314C ov018_021e2754_usa_m2c
#define FadeOutScreen_021e25dc ov018_021e25dc_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define CallInitializeScenePromptControls target_0203566c
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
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


 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 CallInitializeScenePromptControls();
 target_021e2770();
 ReleaseSoundEditorResources_021e47a4();
extern s32 target_021a2be4;
extern s32 target_021a2c48;
extern u8 target_020c0b57;

void ClampInt_021de4e0(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void FadeInScreen_021e2604(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x529C, 0, 0, 8, 4);
}

void ResetMusicSceneGlobalsAndInit(void *arg0) {
    CallInitializeScenePromptControls();
    target_021a2c48 = 0;
    target_021a2be4 = -1;
    target_020c0b57 = 1;
    target_021e2770(arg0);
}

void CallReleaseSoundEditorResources_021e47a4(void) {
    ReleaseSoundEditorResources_021e47a4();
}

void ResetSpriteAt314C(s32 arg0) {
    SetEntryAnimation(arg0 + 0x314C, 0, 0);
}

void FadeOutScreen_021e25dc(s32 arg0) {
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x529C, 0, -0x20, 8, 4);
}

