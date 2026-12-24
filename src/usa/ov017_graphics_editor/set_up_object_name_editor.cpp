#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern MemberCallbackRecord gObjectMenuCallbacks[]; /* the object screen's callback table */
void SetScrollValueBottom_021fb984(GraphicsTextEditor *, int),
    ShowObjectNameScreen(GraphicsObjectMenu *),
    SlideObjectNameLabel(GraphicsObjectMenu *, int);
}

/* Entries of the callback table. */
#define CALLBACK_CANCEL_NAME 40 /* ClearObjectAndShowControl_021fbfd0 */
#define CALLBACK_COMMIT_NAME 41 /* CommitEditedName */

/* Sets the name editor up for the object name: clears the busy flag,
 * enables its two buttons, confirms with CommitEditedName and cancels
 * with ClearObjectAndShowControl_021fbfd0, then restores the frame
 * editor panel. */
extern "C" void SetUpObjectNameEditor(GraphicsObjectMenu *menu) {
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  SetScrollValueBottom_021fb984(&menu->nameEditor, 2);
  JumpObjectMotionToStart(&menu->nameEditor.buttons[0]);
  JumpObjectMotionToStart(&menu->nameEditor.buttons[1]);
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_COMMIT_NAME].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_COMMIT_NAME].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->nameEditor.confirmCallback = p;
  }
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_CANCEL_NAME].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_CANCEL_NAME].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->nameEditor.cancelCallback = p;
  }
  ShowObjectNameScreen(menu);
  SlideObjectNameLabel(menu, 1);
}
