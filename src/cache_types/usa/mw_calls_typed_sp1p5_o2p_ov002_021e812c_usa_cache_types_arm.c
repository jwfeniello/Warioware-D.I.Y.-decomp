/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuEntryDisplay ov002_021e812c_usa_cache_types
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define SortMenuEntriesByScore target_021eb5e4
#define gMessageBank target_021a2760
#define IsTutorialScriptDone target_02034e88
#define RefreshMenuEntryTextTables target_021eb9d4
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define LoadMenuBackgroundResources target_02040bd0
#define LayoutKeyboardTextControls target_020422a8
#define SetMenuMessageTextExpanded target_02043ae4
#define SetMenuPanelControlsVisibility target_021e751c
#define UpdateMenuEntryTabsAndPreview target_021e832c
#define DrawMenuEntryDetails target_021e8550
#define RefreshMenuEntryAndChildren target_021ea6d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

extern M2C_UNK target_021cc990;
extern s32 gMessageBank;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
s32 IsTutorialScriptDone(void *);
s32 RefreshMenuEntryTextTables(void *);
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(void *);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void MoveControlToControl(void *, void *);
void SetEntryAnimation(void *, s32, s32);
void LoadMenuBackgroundResources(void *);
void LayoutKeyboardTextControls(void *, s32);
void SetMenuMessageTextExpanded(void *, s32);
void SetMenuPanelControlsVisibility(void *);
void UpdateMenuEntryTabsAndPreview(void *, s32);
void DrawMenuEntryDetails(void *);
void RefreshMenuEntryAndChildren(void *, void *);
void SortMenuEntriesByScore(void *, void *, s32);

void RefreshMenuEntryDisplay(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  void *temp_r0;
  LayoutKeyboardTextControls(arg0 + 0x12854, 0);
  LoadMenuBackgroundResources(arg0 + 0x12854);
  target_021a2c7c = arg1;
  target_021a2cc0 = arg2;
  target_021a2cc4 = arg3;
  SetMenuPanelControlsVisibility(arg0);
  SetControlVisibility(arg0 + 0x6954, 1);
  SetControlVisibility(arg0 + 0x6B9C, 1);
  SetControlVisibility(arg0 + 0x9064, 1);
  SetControlVisibility(arg0 + 0xFEBC, 1);
  SetControlVisibility(arg0 + 0xFF94, 0);
  SetAnimationActive(arg0 + 0x10104, 0);
  SeekControlAnimationToEnd(arg0 + 0x10104);
  MoveControlToControl(arg0 + 0x7514, (void *) ((target_021a2c7c * 0x170) + (arg0 + 0x6C74)));
  SetEntryAnimation(arg0 + 0x7514, 0, target_021a2c7c);
  MoveControlToControl(arg0 + 0x7684, (void *) (((target_021a2cc0 + 3) * 0x170) + ((s32) (arg0 + 0x6C74))));
  MoveControlToControl(arg0 + 0xADFC, (void *) ((target_021a2cc4 * 0x170) + ((s32) (arg0 + 0x913C))));
  temp_r0 = arg0 + 0x9088;
  *((s16 *) (((u8 *) temp_r0) + 0x14)) = 0;
  *((s16 *) (((u8 *) temp_r0) + 0x16)) = 0;
  UpdateAnimationTimer(temp_r0);
  SortMenuEntriesByScore(arg0, 0, 0);
  loop_1:
  if (RefreshMenuEntryTextTables(arg0) != 0)
  {
    SortMenuEntriesByScore(arg0, 0, 0);
    goto loop_1;
  }

  UpdateMenuEntryTabsAndPreview(arg0, 1);
  RefreshMenuEntryAndChildren(arg0, arg0 + 0x1062C);
  DrawMenuEntryDetails(arg0);
  if (IsTutorialScriptDone(&target_021cc990) == 0)
  {
    return;
  }
  SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&gMessageBank, 0x50006));
}
