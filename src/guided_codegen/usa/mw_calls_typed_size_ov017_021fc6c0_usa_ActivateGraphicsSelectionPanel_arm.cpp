/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressObjectSizeBack ov017_021fc6c0_usa_ActivateGraphicsSelectionPanel
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define gNoCallback target_020bfc00
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define SetAnimationCallback target_0200ee5c
#define SetObjectNameLabelsActive target_021fefa4
#define GetObjectName target_02030f94
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject; /* object chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ResetTextEditorState(GraphicsTextEditor *), OpenTextInputEditor(GraphicsTextEditor *, u8 *),
    SetAnimationActive(GraphicsWidget *, int),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    RestartControlAnimation(void *, int), SetAnimationCallback(void *, int, MemberCallbackRecord),
    SetObjectNameLabelsActive(GraphicsObjectMenu *, int);
/* Returns the object's name (and terminates it). */
u8 *GetObjectName(u8 *, int);
}

#define CALLBACK_SET_UP_NAME_EDITOR 29 /* RestoreGraphicsEditorWidget */

/* Press handler of the size picker's back button: presses it, opens the
 * name editor on the object's name again with its buttons[1] on, marks
 * the scene busy and starts the scene's control animation, which ends in
 * RestoreGraphicsEditorWidget (the object name editor's callbacks). Turns
 * off the back button, clears controlC84's callback and turns on the
 * object name labels. */
extern "C" void PressObjectSizeBack(GraphicsObjectMenu *menu, GraphicsWidget *button) {
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  ResetTextEditorState(&menu->nameEditor);
  OpenTextInputEditor(&menu->nameEditor, GetObjectName(gSaveManagerHigh.game, gGraphicsMenuObject));
  SetAnimationActive(&menu->nameEditor.buttons[1], 1);
  RestartControlAnimation(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_SET_UP_NAME_EDITOR].functionAddress,
                              target_02205524[CALLBACK_SET_UP_NAME_EDITOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  SetAnimationActive(&menu->sizePickerWidgets[SIZE_PICKER_BACK], 0);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  SetObjectNameLabelsActive(menu, 1);
}
