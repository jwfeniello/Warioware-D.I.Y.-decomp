/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferPromptMessage ov005_021e7924_usa_coord_pairs
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define ShowTransferMenuPrompt target_021fcb2c
#define RequestTransferChannelItem target_021ff748
#define ConfigurePromptWindow_020386ec target_020386ec_a296093163
#define StartTransferPromptAction target_021fc26c_a3935904891
#define GetTransferMessageBuffer target_02202524
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ShowControlWithParams target_02012198
#define ConfigurePromptActions_02038290 target_02038290
#define StartTransferPromptIfEnabled target_021e6ce8
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define ResetControlCallbackState target_021fce5c
#define SetTransferSelectionAnimation target_021fce78
#define SetTransferSlotEnabled target_0220185c
#define SetTransferSelectionPreview target_02201e48
#define StartTransferPromptAnimation target_02202800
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
M2C_UNK * GetTransferMessageBuffer(void *, s32);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205ec0;
extern M2C_UNK target_02205ed0;
extern M2C_UNK target_02205f70;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2760;
s32 MarkTransferPromptRequestAndCheckIdle(void);
s8 * ExpandTextMarkers(void *, s8 *);
s8 * GetMessageString(M2C_UNK *, s32);
void * SelectTransferDialogSprites(void *, u32);
void SetMessageArg(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ConfigurePromptActions_02038290(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void target_020386ec(void *, void *, s32, s32);
void StartTransferPromptIfEnabled(void *);
void SetTransferPanelCallback(void *, s8, s32, s32);
void SetTransferPromptCallback(void *, s32, s32, s32);
void target_021fc26c(void *, s32, s32);
void SetTransferDialogText(void *, s8 *, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void target_021fcbf4(void *, u8, s8, s32, s32);
void ResetControlCallbackState(void *);
void SetTransferSelectionAnimation(void *, s32, s32, s32);
void RequestTransferChannelItem(void *, s8);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void StartTransferPromptAnimation(void *, s32, s32);

void ShowTransferPromptMessage(void *arg0) {
    extern void ConfigurePromptWindow_020386ec(void *, void *, Copy2);
    extern void StartTransferPromptAction(void *, Copy2);
    Copy2 local_0_2;


    void *temp_r5;

    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    RequestTransferChannelItem(arg0, 3);
    temp_r5 = SelectTransferDialogSprites(arg0, 2U);
    ShowTransferMenuPrompt(arg0, GetMessageString(&target_021a2760, 0x70048), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xF28);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r5, local_0_2);
    M2C_FIELD(arg0, s8 *, 0x25B4) = 1;
    StartTransferPromptAction(arg0, M2C_FIELD(&target_02205ec0, const Copy2 *, 0x0));
}
