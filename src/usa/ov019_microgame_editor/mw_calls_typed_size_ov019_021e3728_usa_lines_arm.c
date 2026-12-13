/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPanelButton_021e3728 ov019_021e3728_usa_lines
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetEditorIdleTimer target_02039d3c
#define BeginEditorPanelCloseTransition target_02204474
#define BeginEditorPanelReturnTransition target_02204da0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void ActivateButtonAndPlaySound();
extern void ResetEditorIdleTimer();
extern void BeginEditorPanelCloseTransition();
extern void BeginEditorPanelReturnTransition();

/* Touch handler of a panel's close button. In states 12, 13, 28, 29, 63,
 * 65 and 68 or above it does nothing; otherwise it animates the button
 * with a sound, starts the panel's close transition (or the return
 * transition when byte pad2B854 is set) and resets the idle timer. Every
 * state up to 67 has its own case, as in the retail jump table. */
void HandleEditorPanelButton_021e3728(MicrogameEditor *editor, void *button)

{
  switch(editor->state.current) {
  case EDITOR_TOP: case EDITOR_OBJECT_RULE: case 2: case 3: case 4: case 5:
  case 6: case 7: case 8: case 9: case 10: case 11:
    break;
  case 12:
    return;
  case EDITOR_RULE_ITEM:
    return;
  case EDITOR_PICK_CONDITION: case 15: case 16: case 17: case 18: case 19:
  case 20: case 21: case 22: case 23: case 24: case 25:
  case 26: case 27:
    break;
  case EDITOR_EDIT_CONDITION:
    return;
  case 29:
    return;
  case EDITOR_PICK_ACTION: case 31: case 32: case 33: case 34: case 35:
  case 36: case 37: case 38: case 39: case 40: case 41:
  case 42: case 43: case 44: case 45: case 46: case 47:
  case 48: case 49: case 50: case 51: case 52: case 53:
  case 54: case 55: case 56: case 57: case 58: case 59:
  case 60: case 61: case 62:
    break;
  case EDITOR_EDIT_ACTION:
    return;
  case EDITOR_WIN_GROUP:
    break;
  case EDITOR_WIN_CONDITION:
    return;
  case EDITOR_PICK_WIN_CONDITION: case 67:
    break;
  default:
    return;
  }
  ActivateButtonAndPlaySound((int)editor,button,0,1,0);
  /* pad2B854 is read unsigned; the signed field alone compiles differently. */
  if ((u8)editor->pad2B854 == 0) {
    BeginEditorPanelCloseTransition(editor);
  }
  else {
    BeginEditorPanelReturnTransition(editor);
  }
  ResetEditorIdleTimer(editor);
  return;
}
