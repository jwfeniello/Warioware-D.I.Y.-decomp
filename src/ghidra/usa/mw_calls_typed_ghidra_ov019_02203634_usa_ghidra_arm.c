/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorToolbarOffset ov019_02203634_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* How far the object info panel sits lower in the set-up states. */
#define SETUP_PANEL_OFFSET 0x26

/* The y the object info panel moves to: 0 when pad2B854 is set (the
 * return transition) and in states 0 (EDITOR_TOP), 1
 * (EDITOR_OBJECT_RULE), 13 (EDITOR_RULE_ITEM) and 2; 38 in all other
 * states. */
short GetEditorToolbarOffset(MicrogameEditor *editor) {
  short offset;
  int state;

  if ((u8)editor->pad2B854 != 0) {
    return 0;
  }
  state = editor->state.current;
  if (state == EDITOR_TOP) {
    return 0;
  }
  if (state == EDITOR_OBJECT_RULE) {
    return 0;
  }
  if (state == EDITOR_RULE_ITEM) {
    return 0;
  }
  if (state == 2) {
    offset = 0;
  } else {
    offset = SETUP_PANEL_OFFSET;
  }
  return offset;
}
