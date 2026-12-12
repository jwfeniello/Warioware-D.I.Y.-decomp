/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndClearFlag_021f3438 ov018_021f3438_usa_m2c
#define SetVisibleFalse_021f32ec ov018_021f32ec_usa_m2c
#define SetVisibleTrue_021f331c ov018_021f331c_usa_m2c
#define SetVisibleTrue_021f32fc ov018_021f32fc_usa_m2c
#define SetVisibleFalse_021f330c ov018_021f330c_usa_m2c
#define OpenPromptWithModeFlag_021f3378 ov018_021f3378_usa_m2c
#define SetSoundEditorPanelVisibilityNarrow_021f74d8 target_021f74d8
#define SetSceneDirtyFlag target_020022b0
#define AnimatePromptTextFromTable target_02037cf8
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
 AnimatePromptTextFromTable();
 SetSoundEditorPanelVisibilityNarrow_021f74d8();
extern u8 target_021a2b75;

void ExitSceneAndClearFlag_021f3438(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    if (target_021a2b75 != 0) {
        target_021a2b75 = 0;
    }
}

void SetVisibleFalse_021f32ec(M2C_UNK arg0) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(arg0, 0);
}

void SetVisibleTrue_021f331c(M2C_UNK arg0) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(arg0, 1);
}

void SetVisibleTrue_021f32fc(M2C_UNK arg0) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(arg0, 1);
}

void SetVisibleFalse_021f330c(M2C_UNK arg0) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(arg0, 0);
}

void OpenPromptWithModeFlag_021f3378(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_r2;

    if (M2C_FIELD(arg0, s32 *, 0x209EC) == 4) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    AnimatePromptTextFromTable(arg0, arg1, var_r2, 0);
}

