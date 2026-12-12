/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyCanvasSelectionButton ov017_021e9994_usa_m2c_sweep_sp2p4_byte
#define ActivateGraphicsSelectionButton ov017_021e9a34_usa_m2c_sweep_sp2p4_byte
#define RestoreGraphicsSelectionButton ov017_021e9ab0_usa_m2c_sweep_sp2p4_byte
#define StartWidgetMotionAnimated target_0200f954
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplySpriteOnce target_02005bbc
#define ApplySelectionRectangle target_021f1ba0
#define CommitCanvasRectFill target_021f1d0c
#define ApplyGraphicsSelection target_021f1dd4
#define RestoreGraphicsSelectionLayers target_021f1f6c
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
 ApplySpriteOnce();
 StartWidgetMotionAnimated();
 ActivateButtonAndPlaySound();
 ApplySelectionRectangle();
 CommitCanvasRectFill();
 ApplyGraphicsSelection();
 RestoreGraphicsSelectionLayers();

void ApplyCanvasSelectionButton(void *arg0, s32 arg1) {
    s32 temp_r3;
    s32 var_r2;

    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    CommitCanvasRectFill(arg0);
    ApplySelectionRectangle(arg0);
    StartWidgetMotionAnimated(((void *)arg0) + 0x9AA8);
    M2C_FIELD(arg0, u8 *, 0x9AD4) = (u8) (M2C_FIELD(arg0, u8 *, 0x9AD4) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r3 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r3, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r3, u8 *, 0x2C) & ~1) | 1);
    ApplySpriteOnce(((void *)arg0) + 0x2B6C, 0xA1);
}

void ActivateGraphicsSelectionButton(void *arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r2;

    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    ApplyGraphicsSelection(arg0);
    StartWidgetMotionAnimated(((void *)arg0) + 0x9C18);
    M2C_FIELD(arg0, u8 *, 0x9C44) = (u8) (M2C_FIELD(arg0, u8 *, 0x9C44) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r1 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r1, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r1, u8 *, 0x2C) & ~1) | 1);
}

void RestoreGraphicsSelectionButton(void *arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r2;

    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    RestoreGraphicsSelectionLayers(arg0);
    StartWidgetMotionAnimated(((void *)arg0) + 0x9D88);
    M2C_FIELD(arg0, u8 *, 0x9DB4) = (u8) (M2C_FIELD(arg0, u8 *, 0x9DB4) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r1 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r1, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r1, u8 *, 0x2C) & ~1) | 1);
}

