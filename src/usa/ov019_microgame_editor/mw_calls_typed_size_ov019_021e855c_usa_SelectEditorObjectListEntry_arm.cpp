/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectListEntry ov019_021e855c_usa_SelectEditorObjectListEntry
#define IsWinConditionsLocked target_02206698
#define IsRuleItemLocked target_02206510
#define gMicrogameEditorCallbacks target_0220b5e0
#define MoveDisplayObjectToObject target_0200f144
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObjectAt target_0200ef78
#define ReturnMessageBar target_02039864
#define ShowObjectInfoPanel target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define RefreshEditorObjectToolbar target_021fd5b0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The layout that gives the callback table its type: the scene's own
 * control (Parent) sits at 0x38 = 56, so casting a scene member function
 * to a member of the control adjusts `this` by 56. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
/* EditorControl.flags as bit fields: bit 3 is CONTROL_VISIBLE. */
struct Flags {
  u8 low : 3, visible : 1, high : 4;
};
extern "C" {
extern Action gMicrogameEditorCallbacks[];   /* the editor's member callbacks */
int IsWinConditionsLocked(MicrogameEditor *),
    IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int), SetControlVisibility(EditorControl *, int),
    PlaceDisplayObjectAt(EditorControl *, EditorControl *), ReturnMessageBar(MicrogameEditor *),
    ShowObjectInfoPanel(MicrogameEditor *), PositionEditorPanel_02204278(MicrogameEditor *, Callback),
    RefreshEditorObjectToolbar(MicrogameEditor *, int, int, int), PlaySoundEffect(void *, int),
    ResetEditorIdleTimer(MicrogameEditor *);
}

/* The object cursor of the object list. */
#define OBJECT_CURSOR objectButtons[16]

/* Touch handler of an object button (id = object + 1): unless that object
 * is already chosen or the current part is locked (IsWinConditionsLocked
 * for a win condition, IsRuleItemLocked for a rule item; both
 * return 1 when locked), makes it chosenObject and moves the object cursor
 * to the button (sliding when it is already shown). Hides the panel and
 * shows the cursor widget. In EDITOR_TOP it also selects the object, slides
 * the set-up panel off with callback 219 and refreshes the object toolbar.
 * Plays sound 14 and resets the idle timer. */
extern "C" void SelectEditorObjectListEntry(MicrogameEditor *editor,
                                            EditorControl *button) {
  if (editor->chosenObject == button->id - 1)
    return;
  int state = editor->state.current;
  if (state != EDITOR_TOP) {
    if (state == EDITOR_PICK_WIN_CONDITION) {
      if (IsWinConditionsLocked(editor))
        return;
    } else if (IsRuleItemLocked(editor, editor->object, editor->rule,
                                       editor->item))
      return;
  }
  editor->chosenObject = button->id - 1;
  if (((Flags *)&editor->OBJECT_CURSOR.flags)->visible)
    MoveDisplayObjectToObject(&editor->OBJECT_CURSOR, button, 8, 4);
  else {
    SetControlVisibility(&editor->OBJECT_CURSOR, 1);
    PlaceDisplayObjectAt(&editor->OBJECT_CURSOR, button);
  }
  ReturnMessageBar(editor);
  ShowObjectInfoPanel(editor);
  if (editor->state.current == EDITOR_TOP) {
    editor->object = editor->chosenObject;
    PositionEditorPanel_02204278(editor, static_cast<Callback>(gMicrogameEditorCallbacks[219]));
    RefreshEditorObjectToolbar(editor, 0, 0, 1);
  }
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
