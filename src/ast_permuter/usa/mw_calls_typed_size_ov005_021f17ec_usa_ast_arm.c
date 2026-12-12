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
#define gMessageBank target_021a2760
#define CanShowTransferEntry target_021f0880
#define GetCappedSceneCounter target_021f08d0
#define GetActiveTransferEntry target_021f0910
#define GetMessageString target_0200c3cc
#define GetTransferEntryCappedCounter target_021f0774
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK DrawTransferRecordDates();
M2C_UNK SetTransferBrowserControlsVisibility();
M2C_UNK ConfigureTransferSceneLayers();
M2C_UNK ShowTransferModePanelLayout();
M2C_UNK SetTransferPromptCallback();
M2C_UNK SetTransferDialogText();
M2C_UNK SetTransferSlotEnabled();
M2C_UNK DisableAllTransferSlots();
M2C_UNK SetTransferPromptEnabled();
M2C_UNK SetTransferSelectionPreview();
extern M2C_UNK gMessageBank;
extern M2C_UNK target_02204fa0;
extern s32 CanShowTransferEntry();
extern s32 GetCappedSceneCounter();
extern s32 GetActiveTransferEntry();
s32 GetMessageString();
s32 GetTransferEntryCappedCounter();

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
      SetTransferDialogText(arg0, GetMessageString(&gMessageBank, 0x70020), 0);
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

