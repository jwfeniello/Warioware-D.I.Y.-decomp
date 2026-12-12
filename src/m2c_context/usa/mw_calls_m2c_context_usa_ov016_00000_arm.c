/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshScenePaletteIfChanged ov016_021e10a0_usa_context
#define SelectSceneWidgetIfChanged ov016_021e1060_usa_context
#define SelectScenePaletteIfChanged ov016_021e1020_usa_context
#define UpdateWidgetAbsoluteYAnimation ov016_021e1868_usa_context
#define ActivateButtonAndPlaySound target_02037bd4
#define GetAbsoluteY target_0200eeec
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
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


 ActivateButtonAndPlaySound();
 UpdateSceneSelectionPalette();
 UpdateSceneSelectionWidget();
 RefreshScenePaletteWidgets();
extern M2C_UNK target_020c94f4;
extern s32 GetAbsoluteY();

void RefreshScenePaletteIfChanged(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0xC6D0) == temp_r1) {
        return;
    }
    RefreshScenePaletteWidgets(arg0, (s32) temp_r1);
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 0, 0);
}

void SelectSceneWidgetIfChanged(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0xC6CC) == temp_r1) {
        return;
    }
    UpdateSceneSelectionWidget(arg0, (s32) temp_r1);
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 0, 0);
}

void SelectScenePaletteIfChanged(void *arg0, void *arg1) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0xC6C8) == temp_r1) {
        return;
    }
    UpdateSceneSelectionPalette(arg0, (s32) temp_r1);
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 0, 0);
}

void UpdateWidgetAbsoluteYAnimation(s32 arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 1);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (GetAbsoluteY((void *) arg1) - 0xC0));
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 9);
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (GetAbsoluteY((void *) arg1) - 0xC0));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - GetAbsoluteY((void *) arg1));
}

