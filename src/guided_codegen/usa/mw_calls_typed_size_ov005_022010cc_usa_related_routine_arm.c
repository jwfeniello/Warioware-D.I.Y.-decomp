/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptFromContext ov005_022010cc_usa_related_routine
#define ClearTransferPromptIfIdle target_021fc6c4
#define GetTransferContext_020263b8 target_020263b8_a0
#define ClearTransferContextFlags target_022003f0_a1
#define SetTransferPromptCallback target_021fc004_a2268080218
#define IsTransferReceiveModeActive target_021ea9f4
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define GetMessageString target_0200c3cc
#define CopyTilesWithDefault target_01ff87cc
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define ConfigurePromptWindow_020386ec target_020386ec
#define ResetTransferModeWidgets11To12 target_021ebcf4
#define SetupTransferModePanelText target_021ebd38
#define CompleteTransferModeSelection target_021ec0f0
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define DrawTransferModeTilemap target_021fb9c4
#define StartAlternateTransferPromptAction target_021fc350
#define ShowTransferMenuPrompt target_021fcb2c
#define UpdateTransferContextByte target_021ffffc
#define SetTransferSlotEnabled target_0220185c
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
#define Transfer_Call02021ae8 target_02026584_a2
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
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205a80;
extern s32 target_021a2760;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
extern void *target_021a2b90;
s32 IsTransferReceiveModeActive(void *);
s32 MarkTransferPromptRequestAndCheckIdle(void);
s8 * GetMessageString(M2C_UNK *, s32);
void CopyTilesWithDefault(void *, s32, s32);
void PlaySoundEffect(void *, s32);
void SetControlVisibility(void *, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void ResetTransferModeWidgets11To12(void *);
void SetupTransferModePanelText(void *, s32);
void CompleteTransferModeSelection(void *);
void ConfigureTransferSceneLayers(void *, s32);
void ShowTransferModePanelLayout(void *, u32);
void DrawTransferModeTilemap(void *);
void target_021fc004(void *, s32, s32, s32);
void StartAlternateTransferPromptAction(void *, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void UpdateTransferContextByte(void *);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void SetTransferPromptEnabled(void *, s32, s8);
void SetTransferWidgetAnimations(void *, u32);



extern int ClearTransferPromptIfIdle(void);
extern void *GetTransferContext_020263b8(void);
extern void Transfer_Call02021ae8(void *, int);
extern void ClearTransferContextFlags(void *);

void StartTransferPromptFromContext(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if (ClearTransferPromptIfIdle() == 0)
  {
    GetTransferContext_020263b8(); ClearTransferContextFlags(arg0);
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x350));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x354))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
  }
}
