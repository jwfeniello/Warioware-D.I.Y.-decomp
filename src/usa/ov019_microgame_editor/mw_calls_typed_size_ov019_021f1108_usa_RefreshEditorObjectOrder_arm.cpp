/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectOrder ov019_021f1108_usa_RefreshEditorObjectOrder
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
#define CountActiveMicrogameObjects target_020313b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
/* EditorControl.touchState as bit fields: bit 6 is CONTROL_HELD. */
struct ButtonFlags {
  unsigned char unused : 6, held : 1, remaining : 1;
};
extern "C" {
extern u8 gSaveManagerHigh[];
int CountActiveMicrogameObjects(u8 *);
void MoveWidgetToAbsolutePositionAlt(EditorControl *, int, int, int, int), PlaySoundEffect(void *, int);
}
/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))

/* Called with an object's button while it is held, when it is the selected
 * object's: lays the objects out in objectOrder on a diagonal (centred in
 * 15 places; place `row` at (54 + 11 row, 135 - 5 row)), moves the
 * selected object's controls21828 entry and control22DB8 to its place, and
 * sets the drawOrder of each object's four controls (and of control22DB8
 * for the selected one) to its place in the order + 1. Plays sound 213. */
extern "C" void RefreshEditorObjectOrder(MicrogameEditor *editor,
                                         EditorControl *button) {
  if (!((ButtonFlags *)&button->touchState)->held ||
      editor->object != button->id)
    return;
  int count = CountActiveMicrogameObjects(EDITED_GAME);
  for (int i = 0; i < count; i++) {
    int id = editor->objectOrder[i];
    int row = i + (EDITOR_OBJECTS - count) / 2;
    int x = (short)(row * 11 + 54);
    int y = (short)(135 - row * 5);
    if (id == editor->object) {
      MoveWidgetToAbsolutePositionAlt(&editor->controls21828[id], x, y, 8, 4);
      MoveWidgetToAbsolutePositionAlt(&editor->control22DB8, x, y, 8, 4);
      editor->control22DB8.drawOrder = i + 1;
    }
    u8 rank = i + 1;
    editor->controls21828[id].drawOrder = rank;
    editor->controls24870[id].drawOrder = rank;
    editor->controls232E0[id].drawOrder = rank;
    editor->controls25E00[id].drawOrder = rank;
  }
  PlaySoundEffect(editor->soundEffects, 213);
}
