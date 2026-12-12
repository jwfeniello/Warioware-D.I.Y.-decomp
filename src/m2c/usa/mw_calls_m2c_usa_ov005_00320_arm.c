/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShowTransferSelectionPrompt ov005_021ed584_usa_m2c
#define SelectTransferGridWidgetMode0 ov005_021ed590_usa_m2c
#define ResetGlobalStateAndOpenPrompt ov005_021eec68_usa_m2c
#define SelectTransferGridWidgetMode2 ov005_021ed5b0_usa_m2c
#define SelectTransferGridWidgetMode1 ov005_021ed5a0_usa_m2c
#define SelectTransferGridWidget target_021ee064
#define ShowTransferSelectionPrompt target_021ee190
#define OpenTransferredItemScene target_02202d18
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


 SelectTransferGridWidget();
 ShowTransferSelectionPrompt();
 OpenTransferredItemScene();
extern s32 target_020c0b78;
extern s32 target_021a2b80;

void CallShowTransferSelectionPrompt(void) {
    ShowTransferSelectionPrompt();
}

void SelectTransferGridWidgetMode0(void *arg0, s32 arg1) {
    SelectTransferGridWidget(arg0, arg1, 0);
}

void ResetGlobalStateAndOpenPrompt(M2C_UNK arg0) {
    target_020c0b78 = 0;
    OpenTransferredItemScene(arg0, target_021a2b80);
}

void SelectTransferGridWidgetMode2(void *arg0, s32 arg1) {
    SelectTransferGridWidget(arg0, arg1, 2);
}

void SelectTransferGridWidgetMode1(void *arg0, s32 arg1) {
    SelectTransferGridWidget(arg0, arg1, 1);
}

