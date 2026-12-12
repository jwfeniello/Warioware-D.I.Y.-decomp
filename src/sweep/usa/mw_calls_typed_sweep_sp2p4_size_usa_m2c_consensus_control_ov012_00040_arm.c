/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationObjectPreviewPrompt ov012_021e45a8_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetAnimationActive target_0200ee2c
#define gBgLayers target_021a0ad0
#define GetFreeObjectTileCount target_0203135c
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define DrawEditorPromptBackground target_02038ca0
#define LoadObjectPreviewFrames target_021e7208
#define SetCreationCapacitySprite target_021e87d4
#define UpdateObjectCapacityIndicator target_021e9488
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK gBgLayers;
extern M2C_UNK target_021b5d24;
extern s32 gMessageBank;
extern s32 target_021a2c98;
extern s32 target_021ef1d0;
extern s32 target_021ef34c;
s8 * GetMessageString(M2C_UNK *, s32);
u16 GetFreeObjectTileCount(s32);
void LoadTwoResources(M2C_UNK *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetModeIfChanged(void *, s32);
void DrawEditorPromptBackground(void *, void *, s32);
void LoadObjectPreviewFrames(void *);
void target_021e7318(void *);
void SetCreationCapacitySprite(void *, u32);
void target_021e896c(void *, s32, s32);
void UpdateObjectCapacityIndicator(void *);

void ShowCreationObjectPreviewPrompt(void *arg0) {
    s32 var_r2;
    void *temp_r0;

    DrawEditorPromptBackground(arg0, arg0 + 0x2578, (s32) GetMessageString(&gMessageBank, 0xA0018));
    target_021e7318(arg0);
    LoadTwoResources(&target_021ef1d0);
    LoadScreenTilemap(&gBgLayers, &target_021ef34c, 0, 0);
    SetCreationCapacitySprite(arg0, (u32) GetFreeObjectTileCount((s32) &target_021b5d24));
    SetControlVisibility(arg0 + 0x2894, 0);
    SetControlVisibility(arg0 + 0x997C, 0);
    SetControlVisibility(arg0 + 0x17DC4, 0);
    SetControlVisibility(arg0 + 0x182EC, 0);
    SetControlVisibility(arg0 + 0x2F4C, 0);
    SetControlVisibility(arg0 + 0x35E4, 0);
    SetControlVisibility(arg0 + 0x399C, 0);
    SetControlVisibility(arg0 + 0x3D54, 0);
    M2C_FIELD(arg0, u8 *, 0x2F6C) = (u8) (M2C_FIELD(arg0, u8 *, 0x2F6C) | 0x80);
    SetControlVisibility(arg0 + 0x47A4, 1);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD6F4, 0, 0, 8U, 4U);
    SetAnimationActive(arg0 + 0xD6F4, 0);
    var_r2 = 0;
    do {
        *(s8 *)((u8 *)arg0 + 0x1e828 + var_r2) = 1;
        ++var_r2;
    } while (var_r2 < 4);
    LoadObjectPreviewFrames(arg0);
    target_021e896c(arg0, target_021a2c98, 0);
    SetAnimationActive(arg0 + 0xD05C, 0);
    UpdateObjectCapacityIndicator(arg0);
    SetModeIfChanged(arg0 + 0x22E4, (s32) GetMessageString(&gMessageBank, 0xB0004));
}

