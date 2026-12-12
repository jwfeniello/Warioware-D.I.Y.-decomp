/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptPosAndClearFlag_021f1718 ov005_021f1718_usa_ast
#define SetTransferPromptCallback target_021fc004_a2268080218
#define IsTransferRecordSetEmpty target_021efa54
#define HasTransferRecordName_021efb34 target_021efb34
#define HasTransferRecordName_021efb78 target_021efb78
#define HasMatchingTransferRecord target_021efbbc
#define ProcessLastTransferEntry target_021efc68
#define GetTransferEntryCappedCounter target_021f0774
#define CanShowTransferEntry target_021f0880
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define GetCappedSceneCounter target_021f08d0
#define GetActiveTransferEntry target_021f0910
#define CopyTilesWithDefault target_01ff87cc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMessageArg target_0200c250
#define SetControlVisibility target_0200ea20
#define MemFill32_0209561c target_0209561c
#define FormatTransferNumber target_021debec
#define LoadTransferScreenAssets target_021ef884
#define ParseTransferDatesInRange target_021efc30
#define DrawTransferRecordDates target_021f031c
#define UpdateTransferButton12Enabled target_021f1550
#define ResetTransferRecordWidgetPair target_021f15b0
#define SetTransferDialogTextForRecords target_021f15f4
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferDialogText target_021fc71c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define DrawSceneText_02201974 target_02201974
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define SetTransferWidgetAnimations target_022025a8
#define StartTransferPromptAnimation target_02202800
#define LoadTransferRecordData target_02202a90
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205238;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2760;
extern void *target_021a2b90;
s32 IsTransferRecordSetEmpty(void);
s32 HasTransferRecordName_021efb34(s32);
s32 HasTransferRecordName_021efb78(void *);
s32 HasMatchingTransferRecord(void *);
s32 ProcessLastTransferEntry(s32);
s32 GetTransferEntryCappedCounter(void *);
s32 CanShowTransferEntry(void *);
s8 * ExpandTextMarkers(void *, s8 *);
s8 * GetMessageString(M2C_UNK *, s32);
u32 GetCappedSceneCounter(s32);
void * GetActiveTransferEntry(void);
void CopyTilesWithDefault(void *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetMessageArg(void *, s32, s32);
void SetControlVisibility(void *, s32);
void MemFill32_0209561c(u32, s32, u32);
void FormatTransferNumber(s8 *, s32, u32, s32, s32, s32);
void LoadTransferScreenAssets(void *, s32, s32);
void ParseTransferDatesInRange(s32 *, s32 *);
void DrawTransferRecordDates(void *, u32, s32 *, s32);
void UpdateTransferButton12Enabled(void *, s32);
void ResetTransferRecordWidgetPair(void *);
void SetTransferDialogTextForRecords(void *);
void SetTransferBrowserControlsVisibility(void *);
void ConfigureTransferSceneLayers(void *, s32);
void ShowTransferModePanelLayout(void *, u32);
void SetTransferPanelCallback(void *, s8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void SetTransferDialogText(void *, s8 *, s32);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void DisableAllTransferSlots(void *);
void DrawSceneText_02201974(void *, M2C_UNK *, s32, s32, s32, u8);
void RefreshTransferPanelEntrySprites(void *, void *, s32, s32);
void SetTransferPromptEnabled(void *, s32, s8);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void SetTransferWidgetAnimations(void *, u32);
void StartTransferPromptAnimation(void *, s32, s32);
void LoadTransferRecordData(void *, s32, s32);


void SetTransferPromptPosAndClearFlag_021f1718(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x7D0));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x7D4))) - 0x70;
  SetTransferPromptCallback(arg0, 1, local_0_2);
  *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) & (~0x80));
}



