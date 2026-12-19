/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorSpeed ov019_021e90f0_usa_ApplyEditorSelectionMode
#define IsRuleItemLocked target_02206510
#define gMicrogameEditorCallbacks target_0220b5e0
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
#define MoveDisplayObjectToObject target_0200f144
#define SetControlVisibility target_0200ea20
#define StartEditorObjectMotionPreview target_021f908c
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
extern "C" {
extern Action gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern u8 gRandom[];      /* probably a random generator (RandomState) */
int IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item),
    NextMicrogameRandomValue(u8 *);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int),
    SetControlVisibility(EditorPanel *, int), StartEditorObjectMotionPreview(MicrogameEditor *),
    PlaySoundEffect(void *, int), ResetEditorIdleTimer(MicrogameEditor *);
}

/* The speed panel at 0x20948: speedButtons[5] is its cursor. */
#define SPEED_CURSOR speedButtons[5]

/* Touch handler of a speed button: unless the rule item is locked
 * (IsRuleItemLocked returns 1), makes the button's id chosenSpeed and
 * moves the speed cursor to it. In states 40 and 55 clears panelF370's
 * time, hides it and sets its onUpdate to callback 95. In state 52 gives the
 * selected object of the preview a random angle and the chosen speed and
 * restarts its motion preview. Plays sound 14 and resets the idle timer. */
extern "C" void SelectEditorSpeed(MicrogameEditor *editor, EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item))
    return;
  editor->chosenSpeed = button->id;
  MoveDisplayObjectToObject(&editor->SPEED_CURSOR, button, 8, 4);
  switch (editor->state.current) {
  case EDITOR_GO_SPEED:
  case EDITOR_TARGET_SPEED:
    editor->panelF370.time = 0;
    SetControlVisibility(&editor->panelF370, 0);
    *(Callback *)&editor->panelF370.onUpdate = static_cast<Callback>(gMicrogameEditorCallbacks[95]);
    break;
  case EDITOR_ROAM_SPEED:
    editor->runtime.objects[editor->object].angle = NextMicrogameRandomValue(gRandom);
    editor->runtime.objects[editor->object].speed = editor->chosenSpeed;
    StartEditorObjectMotionPreview(editor);
    break;
  }
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
