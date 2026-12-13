/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorRowChoice ov019_021feafc_usa_LoadEditorActionChoices
#define gMessageBank target_021a2760
#define ReadRuleBits target_0202d690
#define GetMessageString target_0200c3cc
#define DrawEditorPromptBackground target_02038ca0
#define ClampUnsigned_021e389c target_021e389c
#define gSaveWriteRecord target_021cb850
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowRuleTextPage target_02203818
#define ShowExamplePage target_02203ea0
#define ShowSwitchPreviewPage target_02203d00
#define ResetEditorPanelControlVisibility target_021fc9c0
#define RefreshRowButtonLabels target_021ff8c8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
extern u8 gMessageBank[];
int ReadRuleBits(const void *bits, int start, int width), ClampUnsigned_021e389c(int, int, int),
    IsObjectRuleSlotUsed(u8 *game, int object, int rule), CountActiveMicrogameObjects(u8 *game),
    GetMessageString(u8 *, int);
void SetControlVisibility(EditorControl *, int), MoveControlToControl(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    ShowRuleTextPage(MicrogameEditor *), ShowExamplePage(MicrogameEditor *),
    ShowSwitchPreviewPage(MicrogameEditor *),
    DrawEditorPromptBackground(MicrogameEditor *, u8 *image, int text),
    ResetEditorPanelControlVisibility(MicrogameEditor *), RefreshRowButtonLabels(MicrogameEditor *);
}
/* EditorControl.flags bit 7 (CONTROL_BUSY, probably "disabled") as a
 * bit-field, as the retail code writes it. */
struct ByteFlags {
  unsigned char low : 7;
  unsigned char high : 1;
};

#define ROW_BUTTONS 4
#define ROW_CURSOR rowButtons[4]

/* Opens the row choice (two to four rowButtons) of a set-up state.
 * pickedValue starts at 0 for a new rule or a changed action unless
 * `refresh` is set; otherwise it is read from the item being edited:
 * start settings 5, 6, 7 (action bits 4-6, 7-9, 10-12), condition states
 * 15, 16, 18, 19, 20, 24 (bits 16-23, four choices), 25, action states 32,
 * 33, 37 (bits 36-37, three choices), 41, 42, 43, 50, 56, 57, and 67 (the
 * win condition's kind - 1); below 0 it becomes 0. Puts the area at (96,
 * 64), shows the state's rows (the others get CONTROL_BUSY). In states 5,
 * 33 and 41 row 1, in states 19 and 20 row 0 (then pickedValue 1 if it
 * was 0) get CONTROL_BUSY when there is no other active object. Puts the
 * row cursor on pickedValue, slides rowPanel in, places the list or the
 * preview panel, draws the state's title prompt (messages
 * 0x14005B-0x14009B) on images[1] and refreshes the action focus. */
extern "C" void OpenEditorRowChoice(MicrogameEditor *editor, int refresh) {
  if (!refresh && (editor->newRule || editor->actionChanged)) {
    editor->pickedValue = 0;
  } else {
    switch (editor->state.current) {
    case 5:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 3), 0,
          1);
      break;
    case 6:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 7, 3), 0,
          1);
      break;
    case 7:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 10, 3), 0,
          1);
      break;
    case 15:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 2), 0,
          1);
      break;
    case 16:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0,
          1);
      break;
    case 18:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 2), 0,
          1);
      break;
    case 19:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 50, 2), 0,
          1);
      break;
    case 20:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 50, 2), 0,
          1);
      break;
    case 24:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 16, 8), 0,
          3);
      break;
    case 25:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0,
          1);
      break;
    case 41:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 4), 0,
          1);
      break;
    case 42:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 3), 0,
          1);
      break;
    case 43:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 15, 3), 0,
          1);
      break;
    case 32:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 2), 0,
          1);
      break;
    case 33:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 10, 2), 0,
          1);
      break;
    case 37:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 36, 2), 0,
          2);
      break;
    case 50:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 3), 0,
          1);
      break;
    case 56:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0,
          1);
      break;
    case 57:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0,
          1);
      break;
    case 67:
      editor->pickedValue =
          ReadRuleBits(&editor->editingWinGroup.conditions[editor->conditionIndex], 0, 4) - 1;
      break;
    }
    if (editor->pickedValue < 0)
      editor->pickedValue = 0;
  }
  editor->areaLeft = 96;
  editor->areaTop = 64;
  int count = 0;
  switch (editor->state.current) {
  case 5:
    count = 2;
    break;
  case 6:
    count = 2;
    break;
  case 7:
    count = 2;
    break;
  case 15:
    count = 2;
    break;
  case 16:
    count = 2;
    break;
  case 18:
    count = 2;
    break;
  case 19:
    count = 2;
    break;
  case 20:
    count = 2;
    break;
  case 24:
    count = 4;
    break;
  case 25:
    count = 2;
    break;
  case 32:
    count = 2;
    break;
  case 33:
    count = 2;
    break;
  case 37:
    count = 3;
    break;
  case 41:
    count = 2;
    break;
  case 42:
    count = 2;
    break;
  case 43:
    count = 2;
    break;
  case 50:
    count = 2;
    break;
  case 56:
    count = 2;
    break;
  case 57:
    count = 2;
    break;
  case 67:
    count = 2;
    break;
  }
  for (int i = 0; i < ROW_BUTTONS; i++) {
    EditorControl *button = &editor->rowButtons[i];
    {
      unsigned char unused = i >= count;
      ((ByteFlags *)&button->flags)->high = unused;
    }
    SetControlVisibility(button, i < count);
  }
  switch (editor->state.current) {
  case 5:
  case 33:
  case 41: {
    int otherObjects;
    u8 **const game = &gSaveWriteRecord;
    otherObjects = CountActiveMicrogameObjects(*game);
    if (IsObjectRuleSlotUsed(*game, editor->object, 0))
      otherObjects--;
    {
      unsigned char disabled = otherObjects <= 0;
      ((ByteFlags *)&editor->rowButtons[1].flags)->high = disabled;
    }
    break;
  }
  case 19:
  case 20: {
    int otherObjects;
    u8 **const game = &gSaveWriteRecord;
    otherObjects = CountActiveMicrogameObjects(*game);
    if (IsObjectRuleSlotUsed(*game, editor->object, 0))
      otherObjects--;
    {
      unsigned char disabled = otherObjects <= 0;
      ((ByteFlags *)&editor->rowButtons[0].flags)->high = disabled;
    }
    if (otherObjects <= 0 && editor->pickedValue == 0)
      editor->pickedValue = 1;
    break;
  }
  }
  MoveControlToControl(&editor->ROW_CURSOR, &editor->rowButtons[editor->pickedValue]);
  ShowSlidingEditorControl_022032e4(editor, &editor->rowPanel, refresh, 1);
  switch (editor->state.current) {
  case 5:
  case 6:
  case 7:
  case 15:
  case 16:
  case 18:
  case 19:
  case 20:
  case 25:
  case 32:
  case 33:
  case 41:
  case 42:
  case 43:
  case 50:
  case 57:
    ShowRuleTextPage(editor);
    break;
  case 37:
    ShowExamplePage(editor);
    break;
  case 24:
  case 56:
  case 67:
    ShowSwitchPreviewPage(editor);
    break;
  }
  switch (editor->state.current) {
  case 5:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140098));
    break;
  case 6:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140091));
    break;
  case 7:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140094));
    break;
  case 15:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140088));
    break;
  case 16:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140087));
    break;
  case 18:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140080));
    break;
  case 19:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007E));
    break;
  case 20:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007F));
    break;
  case 24:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140083));
    break;
  case 25:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007B));
    break;
  case 32:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14006F));
    break;
  case 33:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14006E));
    break;
  case 37:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140069));
    break;
  case 41:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140066));
    break;
  case 42:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140060));
    break;
  case 43:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140063));
    break;
  case 50:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140071));
    break;
  case 56:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x140077));
    break;
  case 57:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14005B));
    break;
  case 67:
    DrawEditorPromptBackground(editor, editor->images[1], GetMessageString(gMessageBank, 0x14009B));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  RefreshRowButtonLabels(editor);
}
