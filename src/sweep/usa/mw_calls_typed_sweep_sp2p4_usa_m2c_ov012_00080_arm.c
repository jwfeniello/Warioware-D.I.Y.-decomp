/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetStackEntryFromTop ov012_021e66a8_usa_m2c_sweep_sp2p4_natural
#define LoadCreationObjectPreview ov012_021e7150_usa_m2c_sweep_sp2p4_natural
#define SetSelectionAndStopAnim ov012_021e7c18_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationFromGlobalOffset ov012_021e7c48_usa_m2c_sweep_sp2p4_byte
#define ShowCreationModeEntryControl ov012_021e8370_usa_m2c_sweep_sp2p4_natural
#define RefreshCreationPreviewWidgets ov012_021e8574_usa_m2c_sweep_sp2p4_byte
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define InitPreviewDescriptor target_02016854
#define LoadObjectPreviewFrames target_021e7208
#define SetCreationCapacitySprite target_021e87d4
#define HasBackgroundPixels target_02030914
#define GetFreeObjectTileCount target_0203135c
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
 SetSpriteAnimationIndex();
 SetControlVisibility();
 SetAnimationActive();
 SetControlPositionAndRefresh();
 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 InitPreviewDescriptor();
 GetSpriteTileOffsetForEngine();
 LoadObjectPreviewFrames();
 SetCreationCapacitySprite();
extern M2C_UNK target_021cad24;
extern s32 target_021a2ca8;
extern s32 target_021a2cb4;
s32 HasBackgroundPixels();
u32 GetFreeObjectTileCount();

s32 GetStackEntryFromTop(void *arg0, s32 arg1) {
    s32 temp_r0;
    void *temp_r2;

    temp_r2 = M2C_FIELD(arg0, void **, 0x10);
    temp_r0 = (M2C_FIELD(temp_r2, s32 *, 0x6C) - 1) - arg1;
    if (temp_r0 >= 0) {
        return M2C_FIELD((temp_r2 + (temp_r0 * 4)), s32 *, 0x4C);
    }
    return -1;
}

void LoadCreationObjectPreview(void *arg0) {
    s16 temp_r0;

    InitPreviewDescriptor(arg0 + 0x1E82C, arg0 + 0x25A0, 0x27, 2);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x296A);
    switch (temp_r0) {
    case 0:
        if (target_021a2ca8 == 0) {
            if (HasBackgroundPixels(M2C_FIELD(&target_021cad24, s32 *, 0xB2C)) == 0) {
                return;
            }
            M2C_FIELD(arg0, void **, 0x1E82C) = (void *) (arg0 + 0x25A0);
            GetSpriteTileOffsetForEngine(arg0 + 0x1E82C);
            return;
        }
        LoadObjectPreviewFrames(arg0);
        return;
    case 2:
        M2C_FIELD(arg0, void **, 0x1E82C) = (void *) (arg0 + 0x25C8);
        GetSpriteTileOffsetForEngine(arg0 + 0x1E82C);
        return;
    }
}

void SetSelectionAndStopAnim(void *arg0, s32 arg1) {
    if (target_021a2cb4 == arg1) {
        return;
    }
    target_021a2cb4 = arg1;
    SetAnimationActive(((void *)arg0) + 0x9734, 0);
}

void SetSpriteAnimationFromGlobalOffset(void *arg0) {
    SetSpriteAnimationIndex(((void *)arg0) + 0x97FC, (s16) (target_021a2cb4 + 0x80));
    M2C_FIELD(arg0, u8 *, 0x9760) = (u8) ((M2C_FIELD(arg0, u8 *, 0x9760) & ~1) | 1);
}

void ShowCreationModeEntryControl(void *arg0, s32 arg1) {
    M2C_UNK var_r1;
    s16 temp_r4;
    s16 temp_r5;
    s32 temp_r0;
    s32 var_r1_2;

    if (target_021a2ca8 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetEntryAnimation(arg0 + 0xB2C4, var_r1, 0);
    temp_r0 = (target_021a2ca8 * 0x170) + (arg0 + 0x9A54);
    temp_r4 = M2C_FIELD(temp_r0, s16 *, 0x14);
    temp_r5 = M2C_FIELD(temp_r0, s16 *, 0x16);
    if (target_021a2ca8 != 0) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    SetControlVisibility(arg0 + 0xB154, var_r1_2);
    if (arg1 != 0) {
        SetControlPositionAndRefresh(arg0 + 0xB2C4, temp_r4, temp_r5);
        SetControlPositionAndRefresh(arg0 + 0xB154, temp_r4, temp_r5);
        return;
    }
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xB2C4, temp_r4, temp_r5, 8, 4);
    if (M2C_FIELD(arg0, s32 *, 0x1E800) != -1) {
        return;
    }
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xB154, temp_r4, temp_r5, 8, 4);
}

void RefreshCreationPreviewWidgets(void *arg0) {
    s32 var_r1;

    SetAnimationActive(((void *)arg0) + 0xCCA4, 0);
    SetAnimationActive(((void *)arg0) + 0xD05C, 0);
    if (target_021a2ca8 != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0xD720) = (u8) ((M2C_FIELD(arg0, u8 *, 0xD720) & ~1) | (var_r1 & 1));
    SetCreationCapacitySprite(arg0, GetFreeObjectTileCount(M2C_FIELD(&target_021cad24, s32 *, 0xB2C)));
}

