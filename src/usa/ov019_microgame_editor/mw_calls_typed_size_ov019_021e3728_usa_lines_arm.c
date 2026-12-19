/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPanelButton_021e3728 ov019_021e3728_usa_lines
#define ShowButtonStateAndPlaySound target_02037bd4
#define ResetEditorIdleTimer target_02039d3c
#define BeginEditorPanelCloseTransition target_02204474
#define BeginEditorPanelReturnTransition target_02204da0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void ShowButtonStateAndPlaySound();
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
  case EDITOR_TOP: case EDITOR_OBJECT_RULE: case EDITOR_LAYER_ORDER: case EDITOR_START_ART: case EDITOR_START_ART_PLAYBACK: case EDITOR_START_PLACE_KIND:
  case EDITOR_START_POINT_OR_AREA: case EDITOR_START_OVERLAP: case EDITOR_START_POINT: case EDITOR_START_AREA: case EDITOR_START_ATTACH_OBJECT: case EDITOR_START_ATTACH_POINT:
    break;
  case EDITOR_START_CONFIRM:
    return;
  case EDITOR_RULE_ITEM:
    return;
  case EDITOR_PICK_CONDITION: case EDITOR_TAP_TARGET: case EDITOR_TIME_KIND: case EDITOR_TIME: case EDITOR_CONTACT_KIND: case EDITOR_TOUCH_SHAPE:
  case EDITOR_OVERLAP_SHAPE: case EDITOR_CONTACT_OBJECT: case EDITOR_CONTACT_AREA: case EDITOR_SWITCH_OBJECT: case EDITOR_SWITCH_TEST: case EDITOR_ART_TEST:
  case EDITOR_ART_TEST_ART: case EDITOR_OUTCOME_TEST:
    break;
  case EDITOR_EDIT_CONDITION:
    return;
  case EDITOR_ASK_ACTION:
    return;
  case EDITOR_PICK_ACTION: case EDITOR_TRAVEL_TYPE: case EDITOR_GO_START_KIND: case EDITOR_GO_START_POINT_OR_OBJECT: case EDITOR_GO_START_POINT: case EDITOR_GO_START_OBJECT:
  case EDITOR_GO_START_OBJECT_POINT: case EDITOR_GO_DIRECTION_KIND: case EDITOR_GO_TARGET_POINT: case EDITOR_GO_DIRECTION: case EDITOR_GO_SPEED: case EDITOR_JUMP_KIND:
  case EDITOR_JUMP_POINT_OR_AREA: case EDITOR_JUMP_OVERLAP: case EDITOR_JUMP_POINT: case EDITOR_JUMP_AREA: case EDITOR_JUMP_OBJECT: case EDITOR_JUMP_OBJECT_POINT:
  case EDITOR_SWAP_OBJECT: case EDITOR_ROAM_STYLE: case EDITOR_ROAM_OVERLAP: case EDITOR_ROAM_AREA: case EDITOR_ROAM_SPEED: case EDITOR_TARGET_OBJECT:
  case EDITOR_TARGET_OBJECT_POINT: case EDITOR_TARGET_SPEED: case EDITOR_SWITCH_ACTION: case EDITOR_ART_ACTION: case EDITOR_ART_ACTION_ART: case EDITOR_ART_ACTION_PLAYBACK:
  case EDITOR_SOUND_CATEGORY: case EDITOR_SOUND: case EDITOR_STAGE_EFFECT:
    break;
  case EDITOR_EDIT_ACTION:
    return;
  case EDITOR_WIN_GROUP:
    break;
  case EDITOR_WIN_CONDITION:
    return;
  case EDITOR_PICK_WIN_CONDITION: case EDITOR_WIN_SWITCH_TEST:
    break;
  default:
    return;
  }
  ShowButtonStateAndPlaySound((int)editor,button,0,1,0);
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
