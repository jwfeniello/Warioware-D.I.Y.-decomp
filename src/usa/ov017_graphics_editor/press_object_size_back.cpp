#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject; /* object chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ResetKeyboardResult(GraphicsTextEditor *), SetKeyboardText(GraphicsTextEditor *, u8 *),
    SetMotionReverse(GraphicsWidget *, int),
    ShowButtonStateAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    StartMotionDelay(void *, int), PlayMotionWithCallback(void *, int, MemberCallbackRecord),
    SlideObjectNameLabel(GraphicsObjectMenu *, int);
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
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  ResetKeyboardResult(&menu->nameEditor);
  SetKeyboardText(&menu->nameEditor, GetObjectName(gSaveManagerHigh.game, gGraphicsMenuObject));
  SetMotionReverse(&menu->nameEditor.buttons[1], 1);
  StartMotionDelay(&menu->vtable38, 8);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_SET_UP_NAME_EDITOR].functionAddress,
                              target_02205524[CALLBACK_SET_UP_NAME_EDITOR].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->animationEndCallback = p;
  }
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  SetMotionReverse(&menu->sizePickerWidgets[SIZE_PICKER_BACK], 0);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  SlideObjectNameLabel(menu, 1);
}
