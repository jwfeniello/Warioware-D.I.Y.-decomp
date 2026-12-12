/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCreationObjectPreviewPrompt ov012_021e45a8_usa_m2c_consensus_control_sweep_sp2p4_indexed_0_0_do_s
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define SetAnimationActive target_0200ee2c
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021b5d24;
extern s32 target_021a2760;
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

    DrawEditorPromptBackground(arg0, arg0 + 0x2578, (s32) GetMessageString(&target_021a2760, 0xA0018));
    target_021e7318(arg0);
    LoadTwoResources(&target_021ef1d0);
    LoadScreenTilemap(&target_021a0ad0, &target_021ef34c, 0, 0);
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
    SetModeIfChanged(arg0 + 0x22E4, (s32) GetMessageString(&target_021a2760, 0xB0004));
}

