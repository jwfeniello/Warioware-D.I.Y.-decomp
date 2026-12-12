/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendTransferModeAndPrompt ov005_021e6d28_usa_condition
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelRequest target_021ff5e0
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ConfigurePromptActions_02038290 target_02038290
#define HideTransferPromptControls target_020387d4
#define StartTransferTransitionWithSound target_021faf08
#define StartTransferPromptAction target_021fc26c
#define SetTransferDialogText target_021fc71c
#define ShowTransferMenuPrompt target_021fcb2c
#define ResetControlCallbackState target_021fce5c
#define SetTransferSelectionAnimation target_021fce78
#define QueueTransferChannelItem target_021ff694
#define SetTransferSlotEnabled target_0220185c
#define StartTransferPromptAnimation target_02202800
#define ConfigureSceneCallbacks_021e67f0 target_021e67f0
#define StartTransferPromptIfEnabled target_021e6ce8
#define GetMessageString target_0200c3cc
#define LoadSaveRecordFromArchive target_0202bef8
#define CheckTransferDoneAndFlag target_021fffb4
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define NormalizeTransferMode target_0220247c
#define GetTransferMessageBuffer target_02202524
#define SelectTransferDialogSprites target_021fc8ec
#define RestoreTransferState target_021e6ec4
#define ShowMenuTransferMessage target_021e7218
#define ConfigureTransferCallbacksAndReset target_021e7a48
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK ExpandTextMarkers();
M2C_UNK SetMessageArg();
M2C_UNK ConfigurePromptActions_02038290();
M2C_UNK HideTransferPromptControls();
M2C_UNK ShowTransferSelectionPreview();
M2C_UNK StartTransferTransitionWithSound();
M2C_UNK StartTransferPromptAction();
M2C_UNK SetTransferDialogText();
M2C_UNK ShowTransferMenuPrompt();
M2C_UNK target_021fcbf4();
M2C_UNK ResetControlCallbackState();
M2C_UNK SetTransferSelectionAnimation();
M2C_UNK QueueTransferChannelRequest();
M2C_UNK QueueTransferChannelItem();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205eb0;
extern M2C_UNK target_02205ed0;
extern M2C_UNK target_02205f30;
extern s32 ConfigureSceneCallbacks_021e67f0();
extern s32 StartTransferPromptIfEnabled();
s32 GetMessageString();
s32 LoadSaveRecordFromArchive();
s32 CheckTransferDoneAndFlag();
s32 CheckTransferSecondaryDoneAndFlag();
s32 NormalizeTransferMode();
s32 GetTransferMessageBuffer();
void * SelectTransferDialogSprites();
void RestoreTransferState();
void ShowMenuTransferMessage();
void ConfigureTransferCallbacksAndReset();

void SendTransferModeAndPrompt(void *arg0) {
    M2C_UNK var_r1;

    M2C_FIELD(arg0, s32 *, 0x25B8) = (s32) M2C_FIELD(arg0, s32 *, 0x25CC);
    QueueTransferChannelRequest(arg0, 0, arg0 + 0x25B8, 4);
    {
        switch (M2C_FIELD(arg0, u8 *, 0x25A1)) {
        default:
            var_r1 = 0;
            break;
        case 0:
            var_r1 = 1;
            break;
        }
    }
    ShowTransferSelectionPreview(arg0, var_r1, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x261C) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xfc8);
}
