/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRowButtonLabels ov019_021ff8c8_usa_RefreshEditorActionFocus
#define DrawRowButtonLabels target_021f6d74
#define LoadRowButtonBackground target_021f7f9c
#define ShowEditorActionChoiceHelp target_021ffb18
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
/* DrawRowButtonLabels draws the labels of the first `rows` row
 * buttons from message `firstMessage` on; LoadRowButtonBackground
 * redraws their backgrounds by `disabled`. */
void DrawRowButtonLabels(MicrogameEditor *, int rows, int firstMessage, u8 *disabled),
    LoadRowButtonBackground(MicrogameEditor *, int rows, u8 *disabled),
    ShowEditorActionChoiceHelp(MicrogameEditor *, int rows);
}
/* EditorControl.flags as bit-fields: bit 3 CONTROL_VISIBLE, bit 7
 * CONTROL_BUSY (probably "disabled"). */
struct ControlFlags {
  unsigned char a : 3, visible : 1, b : 3, busy : 1;
};

#define ROW_BUTTONS 4

/* Relabels the row choice: counts the shown row buttons (up to the last
 * visible one) and notes which have CONTROL_BUSY, then, when any are
 * shown, draws their labels from the state's first message (0x1400A9-
 * 0x1401BB), their backgrounds and the help of the choice. */
extern "C" void RefreshRowButtonLabels(MicrogameEditor *editor) {
  u8 disabled[ROW_BUTTONS];
  int rows = 0;
  for (int i = 0; i < ROW_BUTTONS; i++) {
    EditorControl *button = &editor->rowButtons[i];
    disabled[i] = ((ControlFlags *)&button->flags)->busy ? 1 : 0;
    if (((ControlFlags *)&button->flags)->visible)
      rows = i + 1;
  }
  int firstMessage = -1;
  switch (editor->state.current) {
  case EDITOR_START_PLACE_KIND:
    firstMessage = 0x1400F8;
    break;
  case EDITOR_START_POINT_OR_AREA:
    firstMessage = 0x1400F4;
    break;
  case EDITOR_START_OVERLAP:
    firstMessage = 0x1400F6;
    break;
  case EDITOR_TAP_TARGET:
    firstMessage = 0x1401A1;
    break;
  case EDITOR_TIME_KIND:
    firstMessage = 0x140199;
    break;
  case EDITOR_CONTACT_KIND:
    firstMessage = 0x140165;
    break;
  case EDITOR_TOUCH_SHAPE:
    firstMessage = 0x140161;
    break;
  case EDITOR_OVERLAP_SHAPE:
    firstMessage = 0x140163;
    break;
  case EDITOR_SWITCH_TEST:
    firstMessage = 0x14018C;
    break;
  case EDITOR_ART_TEST:
    firstMessage = 0x140156;
    break;
  case EDITOR_GO_START_KIND:
    firstMessage = 0x1400E1;
    break;
  case EDITOR_GO_START_POINT_OR_OBJECT:
    firstMessage = 0x1400DF;
    break;
  case EDITOR_GO_DIRECTION_KIND:
    firstMessage = 0x1400D3;
    break;
  case EDITOR_JUMP_KIND:
    firstMessage = 0x1400CB;
    break;
  case EDITOR_JUMP_POINT_OR_AREA:
    firstMessage = 0x1400C3;
    break;
  case EDITOR_JUMP_OVERLAP:
    firstMessage = 0x1400C5;
    break;
  case EDITOR_ROAM_OVERLAP:
    firstMessage = 0x1400E9;
    break;
  case EDITOR_SWITCH_ACTION:
    firstMessage = 0x140146;
    break;
  case EDITOR_ART_ACTION:
    firstMessage = 0x1400A9;
    break;
  case EDITOR_WIN_SWITCH_TEST:
    firstMessage = 0x1401BB;
    break;
  }
  if (rows) {
    DrawRowButtonLabels(editor, rows, firstMessage, disabled);
    LoadRowButtonBackground(editor, rows, disabled);
    ShowEditorActionChoiceHelp(editor, rows);
  }
}
