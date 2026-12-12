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
  case 5:
    firstMessage = 0x1400F8;
    break;
  case 6:
    firstMessage = 0x1400F4;
    break;
  case 7:
    firstMessage = 0x1400F6;
    break;
  case 15:
    firstMessage = 0x1401A1;
    break;
  case 16:
    firstMessage = 0x140199;
    break;
  case 18:
    firstMessage = 0x140165;
    break;
  case 19:
    firstMessage = 0x140161;
    break;
  case 20:
    firstMessage = 0x140163;
    break;
  case 24:
    firstMessage = 0x14018C;
    break;
  case 25:
    firstMessage = 0x140156;
    break;
  case 32:
    firstMessage = 0x1400E1;
    break;
  case 33:
    firstMessage = 0x1400DF;
    break;
  case 37:
    firstMessage = 0x1400D3;
    break;
  case 41:
    firstMessage = 0x1400CB;
    break;
  case 42:
    firstMessage = 0x1400C3;
    break;
  case 43:
    firstMessage = 0x1400C5;
    break;
  case 50:
    firstMessage = 0x1400E9;
    break;
  case 56:
    firstMessage = 0x140146;
    break;
  case 57:
    firstMessage = 0x1400A9;
    break;
  case 67:
    firstMessage = 0x1401BB;
    break;
  }
  if (rows) {
    DrawRowButtonLabels(editor, rows, firstMessage, disabled);
    LoadRowButtonBackground(editor, rows, disabled);
    ShowEditorActionChoiceHelp(editor, rows);
  }
}
