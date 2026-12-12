/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferEntryPanel ov005_021f17ec_usa_ast
#define SetTransferSlotEnabled target_0220185c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define DrawTransferRecordDates target_021f031c
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define DisableAllTransferSlots target_0220193c
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define CanShowTransferEntry target_021f0880
#define GetCappedSceneCounter target_021f08d0
#define GetActiveTransferEntry target_021f0910
#define GetMessageString target_0200c3cc
#define GetTransferEntryCappedCounter target_021f0774
#define CopyTilesWithDefault target_01ff87cc
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define MemFill32_0209561c target_0209561c
#define FormatTransferNumber target_021debec
#define LoadTransferScreenAssets target_021ef884
#define ParseTransferDatesInRange target_021efc30
#define SetTransferPanelCallback target_021fbcd8
#define DrawSceneText_02201974 target_02201974
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferWidgetAnimations target_022025a8
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
#define LoadTransferRecordData target_02202a90
#define IsTransferRecordSetEmpty target_021efa54
#define HasTransferRecordName_021efb34 target_021efb34
#define HasTransferRecordName_021efb78 target_021efb78
#define HasMatchingTransferRecord target_021efbbc
#define ProcessLastTransferEntry target_021efc68
#define UpdateTransferButton12Enabled target_021f1550
#define ResetTransferRecordWidgetPair target_021f15b0
#define SetTransferDialogTextForRecords target_021f15f4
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
M2C_UNK CopyTilesWithDefault();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ExpandTextMarkers();
M2C_UNK SetMessageArg();
M2C_UNK SetControlVisibility();
M2C_UNK MemFill32_0209561c();
M2C_UNK FormatTransferNumber();
M2C_UNK LoadTransferScreenAssets();
M2C_UNK ParseTransferDatesInRange();
M2C_UNK DrawTransferRecordDates();
M2C_UNK SetTransferBrowserControlsVisibility();
M2C_UNK ConfigureTransferSceneLayers();
M2C_UNK ShowTransferModePanelLayout();
M2C_UNK SetTransferPanelCallback();
M2C_UNK SetTransferPromptCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK DisableAllTransferSlots();
M2C_UNK DrawSceneText_02201974();
M2C_UNK RefreshTransferPanelEntrySprites();
M2C_UNK SetTransferPromptEnabled();
M2C_UNK SetTransferSelectionPreview();
M2C_UNK SetTransferWidgetAnimations();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
M2C_UNK LoadTransferRecordData();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205238;
extern M2C_UNK target_02205258;
extern M2C_UNK target_02205548;
extern M2C_UNK target_02205730;
extern M2C_UNK target_02205738;
extern M2C_UNK target_02205790;
extern M2C_UNK target_02205fa0;
extern s32 CanShowTransferEntry();
extern s32 GetCappedSceneCounter();
extern s32 GetActiveTransferEntry();
extern void *target_021a2b90;
s32 GetMessageString();
s32 IsTransferRecordSetEmpty();
s32 HasTransferRecordName_021efb34();
s32 HasTransferRecordName_021efb78();
s32 HasMatchingTransferRecord();
s32 GetTransferEntryCappedCounter();
u32 ProcessLastTransferEntry();
void UpdateTransferButton12Enabled();
void ResetTransferRecordWidgetPair();
void SetTransferDialogTextForRecords();


void ShowTransferEntryPanel(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  Copy2 local_0_2;
  s32 var_r4;
  unsigned int new_var;
  u32 temp_r4;
  if (arg3 == 0)
  {
    var_r4 = 0;
    if ((arg1 == 0) && (arg2 == 0))
    {
      var_r4 = 1;
    }
    if (arg1 != 0)
    {
      SetTransferPromptEnabled(arg0, 1, 1);
      new_var = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x7B8));
      *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x7BC))) - 0x70;
      *((s32 *) (&local_0_2.word[0])) = new_var;
      SetTransferPromptCallback(arg0, 1, local_0_2);
      SetTransferDialogText(arg0, GetMessageString(&target_021a2760, 0x70020), 0);
      DisableAllTransferSlots(arg0);
      *((Copy2 *) (((u8 *) arg0) + 0x28dcc)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x7b0));
      SetTransferSlotEnabled(arg0, 0xF, 1, 0);
      *((Copy2 *) (((u8 *) arg0) + 0x28dec)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x590));
      SetTransferSlotEnabled(arg0, 0x13, 1, 0);
      SetTransferSlotEnabled(arg0, 0xF, 1, 1);
      SetTransferSlotEnabled(arg0, 0x13, CanShowTransferEntry(arg0), 1);
      if (arg2 != 0)
      {
        ConfigureTransferSceneLayers(arg0, 1);
      }
      ShowTransferModePanelLayout(arg0, 0xF);
    }
    SetTransferBrowserControlsVisibility(arg0);
    if (var_r4 != 0)
    {
      SetTransferSelectionPreview(arg0, 0, 1, 0);
    }
    if (arg1 != 0)
    {
      SetControlVisibility(arg0 + 0x1810C, GetTransferEntryCappedCounter(arg0));
      *((s16 *) (((u8 *) arg0) + 0x18120)) = 0xCB;
      *((s16 *) (((u8 *) arg0) + 0x18122)) = 0x8D;
      SetSpriteAnimationIndex(arg0 + 0x181D4, 0x60);
      temp_r4 = GetCappedSceneCounter(arg0);
      DrawTransferRecordDates(arg0, temp_r4, GetActiveTransferEntry(arg0), 1);
    }
  }
}



