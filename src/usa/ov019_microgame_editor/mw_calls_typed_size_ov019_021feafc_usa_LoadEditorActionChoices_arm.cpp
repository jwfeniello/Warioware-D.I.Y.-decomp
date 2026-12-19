/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorRowChoice ov019_021feafc_usa_LoadEditorActionChoices
#define gMessageBank target_021a2760
#define ReadRuleBits target_0202d690
#define GetMessageString target_0200c3cc
#define DrawPromptTextLayer target_02038ca0
#define ClampUnsigned_021e389c target_021e389c
#define gSaveWriteRecord target_021cb850
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObjectAt target_0200ef78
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
void SetControlVisibility(EditorControl *, int), PlaceDisplayObjectAt(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_022032e4(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    ShowRuleTextPage(MicrogameEditor *), ShowExamplePage(MicrogameEditor *),
    ShowSwitchPreviewPage(MicrogameEditor *),
    DrawPromptTextLayer(MicrogameEditor *, u8 *image, int text),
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
    case EDITOR_START_PLACE_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 3), 0,
          1);
      break;
    case EDITOR_START_POINT_OR_AREA:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 7, 3), 0,
          1);
      break;
    case EDITOR_START_OVERLAP:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 10, 3), 0,
          1);
      break;
    case EDITOR_TAP_TARGET:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 2), 0,
          1);
      break;
    case EDITOR_TIME_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0,
          1);
      break;
    case EDITOR_CONTACT_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 2), 0,
          1);
      break;
    case EDITOR_TOUCH_SHAPE:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 50, 2), 0,
          1);
      break;
    case EDITOR_OVERLAP_SHAPE:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 50, 2), 0,
          1);
      break;
    case EDITOR_SWITCH_TEST:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 16, 8), 0,
          3);
      break;
    case EDITOR_ART_TEST:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0,
          1);
      break;
    case EDITOR_JUMP_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 4), 0,
          1);
      break;
    case EDITOR_JUMP_POINT_OR_AREA:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 3), 0,
          1);
      break;
    case EDITOR_JUMP_OVERLAP:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 15, 3), 0,
          1);
      break;
    case EDITOR_GO_START_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 8, 2), 0,
          1);
      break;
    case EDITOR_GO_START_POINT_OR_OBJECT:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 10, 2), 0,
          1);
      break;
    case EDITOR_GO_DIRECTION_KIND:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 36, 2), 0,
          2);
      break;
    case EDITOR_ROAM_OVERLAP:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 12, 3), 0,
          1);
      break;
    case EDITOR_SWITCH_ACTION:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0,
          1);
      break;
    case EDITOR_ART_ACTION:
      editor->pickedValue = ClampUnsigned_021e389c(
          ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0,
          1);
      break;
    case EDITOR_WIN_SWITCH_TEST:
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
  case EDITOR_START_PLACE_KIND:
    count = 2;
    break;
  case EDITOR_START_POINT_OR_AREA:
    count = 2;
    break;
  case EDITOR_START_OVERLAP:
    count = 2;
    break;
  case EDITOR_TAP_TARGET:
    count = 2;
    break;
  case EDITOR_TIME_KIND:
    count = 2;
    break;
  case EDITOR_CONTACT_KIND:
    count = 2;
    break;
  case EDITOR_TOUCH_SHAPE:
    count = 2;
    break;
  case EDITOR_OVERLAP_SHAPE:
    count = 2;
    break;
  case EDITOR_SWITCH_TEST:
    count = 4;
    break;
  case EDITOR_ART_TEST:
    count = 2;
    break;
  case EDITOR_GO_START_KIND:
    count = 2;
    break;
  case EDITOR_GO_START_POINT_OR_OBJECT:
    count = 2;
    break;
  case EDITOR_GO_DIRECTION_KIND:
    count = 3;
    break;
  case EDITOR_JUMP_KIND:
    count = 2;
    break;
  case EDITOR_JUMP_POINT_OR_AREA:
    count = 2;
    break;
  case EDITOR_JUMP_OVERLAP:
    count = 2;
    break;
  case EDITOR_ROAM_OVERLAP:
    count = 2;
    break;
  case EDITOR_SWITCH_ACTION:
    count = 2;
    break;
  case EDITOR_ART_ACTION:
    count = 2;
    break;
  case EDITOR_WIN_SWITCH_TEST:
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
  case EDITOR_START_PLACE_KIND:
  case EDITOR_GO_START_POINT_OR_OBJECT:
  case EDITOR_JUMP_KIND: {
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
  case EDITOR_TOUCH_SHAPE:
  case EDITOR_OVERLAP_SHAPE: {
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
  PlaceDisplayObjectAt(&editor->ROW_CURSOR, &editor->rowButtons[editor->pickedValue]);
  ShowSlidingEditorControl_022032e4(editor, &editor->rowPanel, refresh, 1);
  switch (editor->state.current) {
  case EDITOR_START_PLACE_KIND:
  case EDITOR_START_POINT_OR_AREA:
  case EDITOR_START_OVERLAP:
  case EDITOR_TAP_TARGET:
  case EDITOR_TIME_KIND:
  case EDITOR_CONTACT_KIND:
  case EDITOR_TOUCH_SHAPE:
  case EDITOR_OVERLAP_SHAPE:
  case EDITOR_ART_TEST:
  case EDITOR_GO_START_KIND:
  case EDITOR_GO_START_POINT_OR_OBJECT:
  case EDITOR_JUMP_KIND:
  case EDITOR_JUMP_POINT_OR_AREA:
  case EDITOR_JUMP_OVERLAP:
  case EDITOR_ROAM_OVERLAP:
  case EDITOR_ART_ACTION:
    ShowRuleTextPage(editor);
    break;
  case EDITOR_GO_DIRECTION_KIND:
    ShowExamplePage(editor);
    break;
  case EDITOR_SWITCH_TEST:
  case EDITOR_SWITCH_ACTION:
  case EDITOR_WIN_SWITCH_TEST:
    ShowSwitchPreviewPage(editor);
    break;
  }
  switch (editor->state.current) {
  case EDITOR_START_PLACE_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140098));
    break;
  case EDITOR_START_POINT_OR_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140091));
    break;
  case EDITOR_START_OVERLAP:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140094));
    break;
  case EDITOR_TAP_TARGET:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140088));
    break;
  case EDITOR_TIME_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140087));
    break;
  case EDITOR_CONTACT_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140080));
    break;
  case EDITOR_TOUCH_SHAPE:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007E));
    break;
  case EDITOR_OVERLAP_SHAPE:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007F));
    break;
  case EDITOR_SWITCH_TEST:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140083));
    break;
  case EDITOR_ART_TEST:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14007B));
    break;
  case EDITOR_GO_START_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14006F));
    break;
  case EDITOR_GO_START_POINT_OR_OBJECT:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14006E));
    break;
  case EDITOR_GO_DIRECTION_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140069));
    break;
  case EDITOR_JUMP_KIND:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140066));
    break;
  case EDITOR_JUMP_POINT_OR_AREA:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140060));
    break;
  case EDITOR_JUMP_OVERLAP:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140063));
    break;
  case EDITOR_ROAM_OVERLAP:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140071));
    break;
  case EDITOR_SWITCH_ACTION:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x140077));
    break;
  case EDITOR_ART_ACTION:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14005B));
    break;
  case EDITOR_WIN_SWITCH_TEST:
    DrawPromptTextLayer(editor, editor->images[1], GetMessageString(gMessageBank, 0x14009B));
    break;
  }
  ResetEditorPanelControlVisibility(editor);
  RefreshRowButtonLabels(editor);
}
