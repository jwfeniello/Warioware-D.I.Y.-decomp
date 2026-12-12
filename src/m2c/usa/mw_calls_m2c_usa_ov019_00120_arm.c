/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAnimationFrameControls_021effb0 ov019_021effb0_usa_m2c
#define RefreshEditorAndShowWidgets ov019_021eff6c_usa_m2c
#define ToggleEditorFlagBit ov019_021f0550_usa_m2c
#define DrawObjectAnimationName target_021f1790
#define RefreshAnimationFrameControls target_021f9654
#define ResetEditorDragCursor target_022011e0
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


 DrawObjectAnimationName();
 RefreshAnimationFrameControls();
 ResetEditorDragCursor();

void RefreshAnimationFrameControls_021effb0(void *arg0, void *arg1) {
    DrawObjectAnimationName(arg0, M2C_FIELD(arg0, s32 *, 0x2B814), M2C_FIELD(arg0, u32 *, 0x2B818));
    M2C_FIELD(arg1, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg1, u8 *, 0x2C) & ~1) | 1);
    RefreshAnimationFrameControls(arg0);
}

void RefreshEditorAndShowWidgets(void *arg0) {
    DrawObjectAnimationName(arg0, M2C_FIELD(arg0, s32 *, 0x2B814), M2C_FIELD(arg0, u32 *, 0xEBCC));
    M2C_FIELD(arg0, u8 *, 0xDB44) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDB44) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xDCB4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDCB4) & ~1) | 1);
}

void ToggleEditorFlagBit(void *arg0) {
    M2C_UNK var_r1;

    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1F448) << 0x1C) >> 0x1F) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    ResetEditorDragCursor(arg0, var_r1);
}

