/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideInactiveEditorPanel ov019_021e9ca4_usa_HideInactiveEditorPanel
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* An EditorControl with its flags as bit fields: bit 3 is CONTROL_VISIBLE,
 * bit 7 CONTROL_BUSY. Taking the address of the bit-field byte inside
 * EditorControl compiles differently. */
struct FlagControl {
  u8 pad[32];
  unsigned char b0 : 3, shown : 1, b1 : 3, busy : 1;
  u8 rest[335];
};
extern "C" void SetAnimationActive(EditorControl *, int);

/* Deactivates toolbar control 9 when none of the 15 object buttons
 * (objectButtons[1 + object]) is shown and free of CONTROL_BUSY. */
extern "C" void HideInactiveEditorPanel(MicrogameEditor *editor) {
  int active = 0;
  for (int i = 0; i < EDITOR_OBJECTS; i++) {
    FlagControl *button = &((FlagControl *)editor->objectButtons)[i + 1];
    if (button->shown) {
      if (!button->busy)
        active = 1;
    }
  }
  if (!active)
    SetAnimationActive(&editor->controls2AC8[9], 0);
}
