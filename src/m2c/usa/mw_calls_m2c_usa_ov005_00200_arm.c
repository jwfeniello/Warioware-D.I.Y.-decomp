/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallOpenMenuMessage_021e9060 ov005_021e9054_usa_m2c
#define StartTransferPromptIfChannelIdleWithFlag ov005_021e9720_usa_m2c
#define StartTransferPromptIfChannelIdleNoFlag ov005_021e987c_usa_m2c
#define CallOpenMenuMessage_021e9a2c ov005_021e9a20_usa_m2c
#define ResetTransferSelectionPreviewBThunkA ov005_021e9310_usa_m2c
#define StartTransferPromptIfChannelIdle target_021e988c
#define OpenMenuMessage_021e9060 target_021e9060
#define OpenMenuMessage_021e9a2c target_021e9a2c
#define ResetTransferSelectionPreview_StoredMode target_021f9f98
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


 OpenMenuMessage_021e9060();
 StartTransferPromptIfChannelIdle();
 OpenMenuMessage_021e9a2c();
 ResetTransferSelectionPreview_StoredMode();

void CallOpenMenuMessage_021e9060(void) {
    OpenMenuMessage_021e9060();
}

void StartTransferPromptIfChannelIdleWithFlag(void *arg0) {
    StartTransferPromptIfChannelIdle(arg0, 1);
}

void StartTransferPromptIfChannelIdleNoFlag(void *arg0) {
    StartTransferPromptIfChannelIdle(arg0, 0);
}

void CallOpenMenuMessage_021e9a2c(void) {
    OpenMenuMessage_021e9a2c();
}

void ResetTransferSelectionPreviewBThunkA(void *arg0) {
    ResetTransferSelectionPreview_StoredMode(arg0, 0);
}

