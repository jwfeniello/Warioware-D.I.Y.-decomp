/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSelectionPreviewControlsMode0 ov005_021e65dc_usa_m2c
#define UpdateTransferSelectionPreviewControlsMode1 ov005_021e65ec_usa_m2c
#define ResumeTransferPromptIfIdleNoFlag ov005_021e6284_usa_m2c
#define ResumeTransferPromptIfIdleWithFlag ov005_021e6294_usa_m2c
#define UpdateTransferSelectionResponse ov005_021e59a8_usa_m2c
#define SetTransferToggleOn ov005_021e5d18_usa_m2c
#define SetTransferToggleOff ov005_021e5d28_usa_m2c
#define SetTransferToggleState target_021e5cbc
#define ResumeTransferPromptIfIdle target_021e6204
#define UpdateTransferSelectionPreviewControls target_021e660c
#define HideTransferIconsAndSetPos_148 target_020360ac
#define DispatchTransferResponse target_021e69ec
#define IsTransferIdleFlagClear target_0220286c
#define IsTransferWidgetActive target_02202b54
#define ReadTransferSelectionAndReply target_021e5a34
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


 HideTransferIconsAndSetPos_148();
 SetTransferToggleState();
 ResumeTransferPromptIfIdle();
 UpdateTransferSelectionPreviewControls();
 DispatchTransferResponse();
s32 IsTransferIdleFlagClear();
s32 IsTransferWidgetActive();
u8 ReadTransferSelectionAndReply();

void UpdateTransferSelectionPreviewControlsMode0(M2C_UNK arg0, M2C_UNK arg1) {
    UpdateTransferSelectionPreviewControls(arg0, arg1, 0);
}

void UpdateTransferSelectionPreviewControlsMode1(M2C_UNK arg0, M2C_UNK arg1) {
    UpdateTransferSelectionPreviewControls(arg0, arg1, 1);
}

void ResumeTransferPromptIfIdleNoFlag(void *arg0) {
    ResumeTransferPromptIfIdle(arg0, 0);
}

void ResumeTransferPromptIfIdleWithFlag(void *arg0) {
    ResumeTransferPromptIfIdle(arg0, 1);
}

void UpdateTransferSelectionResponse(void *arg0) {
    u8 temp_r5;

    if (IsTransferIdleFlagClear() == 0) {
        return;
    }
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1BC) << 0x1C) >> 0x1F) != 0) {
        temp_r5 = ReadTransferSelectionAndReply(M2C_FIELD(arg0, void **, 0x28E7C), 0);
        if (IsTransferWidgetActive(arg0) == 0) {
            return;
        }
        if ((u32) (temp_r5 - 1) > 1U) {
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
            return;
        }
        HideTransferIconsAndSetPos_148(arg0);
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    DispatchTransferResponse(arg0);
}

void SetTransferToggleOn(void *arg0, void *arg1) {
    SetTransferToggleState(arg0, arg1, 1U);
}

void SetTransferToggleOff(void *arg0, void *arg1) {
    SetTransferToggleState(arg0, arg1, 0U);
}

