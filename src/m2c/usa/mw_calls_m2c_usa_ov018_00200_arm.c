/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithFlagTrue_021f3264 ov018_021f3264_usa_m2c
#define ApplyFirstSoundPatternAndPrompt ov018_021f305c_usa_m2c
#define ApplySecondSoundPatternAndPrompt ov018_021f31c8_usa_m2c
#define ShowSoundEditorControls ov018_021f02ac_usa_m2c
#define CallWithFlagTrue_021f32dc ov018_021f32dc_usa_m2c
#define RefreshSoundPatternPrompt ov018_021f2eb8_usa_m2c
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define RestoreSoundControlGrid target_021f1d08
#define SetAnimationActive target_0200ee2c
#define SetSoundEditorPanelVisibilityWide_021f7428 target_021f7428
#define HideElementAtD4C target_0203984c
#define ApplySoundPatternFirstValues target_021f4d60
#define ApplySoundPatternSecondValues target_021f4dac
#define ApplySoundPatternThirdValues target_021f4df8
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


 SetControlVisibility();
 SetAnimationActive();
 SetPromptTextImmediate();
 HideElementAtD4C();
 RestoreSoundControlGrid();
 ApplySoundPatternFirstValues();
 ApplySoundPatternSecondValues();
 ApplySoundPatternThirdValues();
 SetSoundEditorPanelVisibilityWide_021f7428();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern u8 target_021a2b75;
s32 GetMessageString();

void CallWithFlagTrue_021f3264(void *arg0) {
    SetSoundEditorPanelVisibilityWide_021f7428(arg0, 1);
}

void ApplyFirstSoundPatternAndPrompt(void *arg0) {
    ApplySoundPatternFirstValues(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    RestoreSoundControlGrid(arg0);
    SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0x130053));
}

void ApplySecondSoundPatternAndPrompt(void *arg0) {
    ApplySoundPatternSecondValues(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    RestoreSoundControlGrid(arg0);
    SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0x130006));
}

void ShowSoundEditorControls(s32 arg0) {
    SetControlVisibility(arg0 + 0xE594, 1);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x17;
    SetAnimationActive(arg0 + 0xC84, 1);
    SetControlVisibility(arg0 + 0xC724, 1);
    SetAnimationActive(arg0 + 0xC894, 1);
    if (target_021a2b75 == 0) {
        return;
    }
    SetControlVisibility(arg0 + 0xC124, 1);
}

void CallWithFlagTrue_021f32dc(void *arg0) {
    SetSoundEditorPanelVisibilityWide_021f7428(arg0, 1);
}

void RefreshSoundPatternPrompt(void *arg0) {
    HideElementAtD4C();
    ApplySoundPatternThirdValues(arg0, (u8) M2C_FIELD(arg0, s32 *, 0x209EC));
    RestoreSoundControlGrid(arg0);
    if (M2C_FIELD(arg0, s32 *, 0x209EC) == 4) {
        SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0x130041));
        return;
    }
    SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0x130040));
}

