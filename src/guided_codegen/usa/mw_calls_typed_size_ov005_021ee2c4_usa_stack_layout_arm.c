/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTransferPromptTransitionStep ov005_021ee2c4_usa_stack_layout
#define ReplaceTransferPromptCallback target_021fc664_a2444853730
#define BeginTransferPromptTransition target_021ee264_a3935904891
#define GetArrayElement16 target_02088374
#define GetCurrentTransferEntryName target_021ee154
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMessageArg target_0200c250
#define ConfigurePromptWindow_020386ec target_020386ec
#define UpdateTransferSlotActions target_021ed7dc
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define StartAlternateTransferPromptAction target_021fc350
#define ShowTransferMenuPrompt target_021fcb2c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define SetTransferSelectionPreview target_02201e48
#define UpdateTransferEntrySprites target_022026c4
#define StartTransferPromptAnimation target_02202800
#define HideTransferPanel target_02202e40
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct {
  u32 word[2];
} Copy2;
typedef struct {
  u32 word[3];
} Copy3;
typedef struct {
  u32 word[4];
} Copy4;
typedef struct {
  u32 word[5];
} Copy5;
typedef struct {
  u32 word[6];
} Copy6;
typedef struct {
  u32 word[7];
} Copy7;
typedef struct {
  u32 word[8];
} Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205340;
extern M2C_UNK target_02205908;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2760;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
s32 GetArrayElement16(void *, u32);
s32 GetCurrentTransferEntryName(void);
s32 MarkTransferPromptRequestAndCheckIdle(void);
s32 target_021fc664(void *, s32, s32);
s8 *ExpandTextMarkers(void *, s8 *);
s8 *GetMessageString(M2C_UNK *, s32);
void *SelectTransferDialogSprites(void *, u32);
void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetMessageArg(void *, s32, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void UpdateTransferSlotActions(void *);
void target_021eda80(void *, s32, s32);
void target_021ee264(void *);
void SetTransferPanelCallback(void *, s8, s32, s32);
void SetTransferPromptCallback(void *, s32, s32, s32);
void StartAlternateTransferPromptAction(void *, s32, s32);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void DisableAllTransferSlots(void *);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void UpdateTransferEntrySprites(void *, void *);
void StartTransferPromptAnimation(void *, s32, s32);
void HideTransferPanel(void *);
void UpdateTransferNumberWidgets(void *, s32);

void BeginTransferPromptTransitionStep(void *arg0) {
  extern s32 ReplaceTransferPromptCallback(void *, Copy2);
  extern void BeginTransferPromptTransition(void *, Copy2);
  Copy2 local_0_2;

  if ((ReplaceTransferPromptCallback(
           arg0, M2C_FIELD(&target_02205340, const Copy2 *, 0x0)) != 0) &&
      (M2C_FIELD(arg0, u8 *, 0x2551) != 0)) {
    if (target_021a2bd8 == 0) {
      (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0x9A0);
      (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0x9A4);
    } else {
      (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0x998);
      (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0x99C);
    }
    BeginTransferPromptTransition(arg0, local_0_2);
  }
}
