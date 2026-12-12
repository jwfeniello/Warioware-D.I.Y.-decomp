/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSizeChangeDisabled ov012_021e5c30_usa_m2c
#define DrawObjectSizeChangeEnabled ov012_021e5c20_usa_m2c
#define CallShowCreationModePanelB ov012_021e44dc_usa_m2c
#define CallShowCreationModePanelA ov012_021e3f20_usa_m2c
#define TailCallLocalFunc_021e4ea8 ov012_021e4ea8_usa_m2c
#define ShowCreationModePanel target_021e3f2c
#define DrawObjectSizeChange_021e5b30 target_021e5b30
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


 ShowCreationModePanel();
 target_021e4c38();
 DrawObjectSizeChange_021e5b30();

void DrawObjectSizeChangeDisabled(s32 arg0) {
    DrawObjectSizeChange_021e5b30(arg0, 0);
}

void DrawObjectSizeChangeEnabled(s32 arg0) {
    DrawObjectSizeChange_021e5b30(arg0, 1);
}

void CallShowCreationModePanelB(void) {
    ShowCreationModePanel();
}

void CallShowCreationModePanelA(void) {
    ShowCreationModePanel();
}

void TailCallLocalFunc_021e4ea8(void) {
    target_021e4c38();
}

