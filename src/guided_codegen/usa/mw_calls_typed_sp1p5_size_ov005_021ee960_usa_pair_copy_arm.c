/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferRecordPayloadLoad ov005_021ee960_usa_pair_copy
#define GetTransferRecordInPair target_021ed528
#define GetTransferRecordPayloadBuffer target_02202954
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
#define PlaySoundEffect target_02005ba4
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define GetMessageString target_0200c3cc
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_020386ec target_020386ec
#define GetArrayElement16 target_02088374
#define DynamicCast target_020b6384
#define UpdateTransferSlotActions target_021ed7dc
#define GetCurrentTransferEntryName target_021ee154
#define ConfigureTransferSelectionBindings target_021f9d50
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define StartAlternateTransferPromptAction target_021fc350
#define SetTransferDialogText target_021fc71c
#define SelectTransferDialogSprites target_021fc8ec
#define ShowTransferMenuPrompt target_021fcb2c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define SetTransferSelectionPreview target_02201e48
#define OpenTransferRecordEntryPreview target_022021d4
#define RequestTransferPreviewRefresh target_022022b0
#define UpdateTransferEntrySprites target_022026c4
#define StartTransferPromptAnimation target_02202800
#define FindTransferRecordSlot target_02202ae0
#define HideTransferPanel target_02202e40
#define SetTransferRecordCount target_02202ec4
#define UpdateTransferNumberWidgets target_02202f1c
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205908;
extern M2C_UNK target_02205fa0;
extern s32 PlaySoundEffect();
extern s32 ExpandTextMarkers();
extern s32 SetMessageArg();
extern s32 GetMessageString();
extern s32 SetEntryAnimation();
extern s32 ActivateButtonAndPlaySound();
extern s32 ConfigurePromptWindow_020386ec();
extern s32 GetArrayElement16();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2b80;
extern s32 target_021a2b84;
extern s32 target_021a2b90;
extern s32 target_021a2bb8;
extern s32 target_021a2bc8;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
extern s32 GetTransferRecordInPair();
extern s32 UpdateTransferSlotActions();
extern s32 target_021eda80();
extern s32 GetCurrentTransferEntryName();
extern s32 ConfigureTransferSelectionBindings();
extern s32 SetTransferPanelCallback();
extern s32 SetTransferPromptCallback();
extern s32 MarkTransferPromptRequestAndCheckIdle();
extern s32 StartAlternateTransferPromptAction();
extern s32 SetTransferDialogText();
extern s32 SelectTransferDialogSprites();
extern s32 ShowTransferMenuPrompt();
extern s32 SetTransferSlotEnabled();
extern s32 DisableAllTransferSlots();
extern s32 SetTransferSelectionPreview();
extern s32 OpenTransferRecordEntryPreview();
extern s32 RequestTransferPreviewRefresh();
extern s32 UpdateTransferEntrySprites();
extern s32 StartTransferPromptAnimation();
extern s32 GetTransferRecordPayloadBuffer();
extern s32 FindTransferRecordSlot();
extern s32 HideTransferPanel();
extern s32 SetTransferRecordCount();
extern s32 UpdateTransferNumberWidgets();
extern s32 StartTransferPayloadLoad();
extern s32 StartTransferPayloadLoadAlt();

void StartTransferRecordPayloadLoad(void *arg0) {
    s32 sp0;
    s32 temp_r1;
    void *temp_r4;

    temp_r4 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    sp0 = 0;
    temp_r1 = GetTransferRecordPayloadBuffer((s32) arg0, (void **) target_021a2b80, &sp0);
    if (M2C_FIELD(temp_r4, s32 *, 0x14) == sp0) {
        StartTransferPayloadLoadAlt((u32 *) arg0, temp_r1, sp0, 0);
    } else {
        StartTransferPayloadLoad((u32 *) arg0, temp_r1, sp0, 0);
    }
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, s32 *, 0x498)); }
}
