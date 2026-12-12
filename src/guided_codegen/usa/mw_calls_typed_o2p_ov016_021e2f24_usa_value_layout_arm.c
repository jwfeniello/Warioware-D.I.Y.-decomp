/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneSelectionScreen ov016_021e2f24_usa_value_layout
#define SeekControlAnimationToEnd target_0200e360
#define ConfigureSceneDisplayControls target_021e296c
#define InitializeSceneSelectionWidgets target_021e2abc
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define OpenTextPreviewEditor target_021e3dec
#define ConfigureSceneDisplayWindow target_021e4064
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_021a2ca0;
u32 SeekControlAnimationToEnd(void *);
void ConfigureSceneDisplayControls(void *);
void InitializeSceneSelectionWidgets(s32);
void UpdateSceneSelectionPalette(void *, s32);
void UpdateSceneSelectionWidget(void *, s32);
void RefreshScenePaletteWidgets(void *, s32);
void UpdateScenePaletteButton(void *, s32);
void OpenTextPreviewEditor(void *);
void ConfigureSceneDisplayWindow(void *, u32);

void InitSceneSelectionScreen(void *arg0, u8 arg1) {
    s32 var_r7;

    switch (target_021a2ca0) {
    case 0:
        if (arg1 != 0) {
            ConfigureSceneDisplayControls(arg0);
            return;
        }
        int v=4;M2C_FIELD(arg0, s32 *, 0xC6C0) = v;
        ConfigureSceneDisplayWindow(arg0, M2C_FIELD(arg0, s32 *, 0xC6C0));
        UpdateSceneSelectionPalette(arg0, M2C_FIELD(arg0, s32 *, 0xC6C8));
        UpdateSceneSelectionWidget(arg0, M2C_FIELD(arg0, s32 *, 0xC6CC));
        RefreshScenePaletteWidgets(arg0, M2C_FIELD(arg0, s32 *, 0xC6D0));
        UpdateScenePaletteButton(arg0, M2C_FIELD(arg0, s32 *, 0xC6D4));
        OpenTextPreviewEditor(arg0);
        var_r7 = 0;
        do {
            SeekControlAnimationToEnd((void *) ((var_r7 * 0x170) + (s32) (arg0 + 0x56F0)));
            var_r7 += 1;
        } while (var_r7 < 3);
        SeekControlAnimationToEnd(arg0 + 0xC84);
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xC6C0) = 5;
        InitializeSceneSelectionWidgets((s32) arg0);
        return;
    }
}
