/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferSelectionPreviewBThunkD ov005_021f2840_usa_m2c
#define ClampInt_021f384c ov005_021f384c_usa_m2c
#define CallOpenSelectedMenuPrompt_021f5de0 ov005_021f338c_usa_m2c
#define ResetTransferSelectionPreviewBThunkE ov005_021f2850_usa_m2c
#define EnableTransferRecordActionButtons ov005_021f3790_usa_m2c
#define SelectTransferPage2 ov005_021f3544_usa_m2c
#define SelectTransferPage1 ov005_021f352c_usa_m2c
#define SelectTransferPage0 ov005_021f3514_usa_m2c
#define ResetTransferSelectionPreview_StoredMode target_021f9f98
#define SetTransferRecordActionButtons target_021f5a68
#define OpenSelectedMenuPrompt_021f5de0 target_021f5de0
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


 target_021f3d1c();
 SetTransferRecordActionButtons();
 OpenSelectedMenuPrompt_021f5de0();
 ResetTransferSelectionPreview_StoredMode();

void ResetTransferSelectionPreviewBThunkD(M2C_UNK arg0) {
    ResetTransferSelectionPreview_StoredMode(arg0, 0);
}

void ClampInt_021f384c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void CallOpenSelectedMenuPrompt_021f5de0(void) {
    OpenSelectedMenuPrompt_021f5de0();
}

void ResetTransferSelectionPreviewBThunkE(M2C_UNK arg0) {
    ResetTransferSelectionPreview_StoredMode(arg0, 0);
}

void EnableTransferRecordActionButtons(void *arg0) {
    SetTransferRecordActionButtons(arg0, 1);
}

void SelectTransferPage2(void *arg0) {
    target_021f3d1c(arg0, 2, 0, 0);
}

void SelectTransferPage1(void *arg0) {
    target_021f3d1c(arg0, 1, 0, 0);
}

void SelectTransferPage0(void *arg0) {
    target_021f3d1c(arg0, 0, 0, 0);
}

