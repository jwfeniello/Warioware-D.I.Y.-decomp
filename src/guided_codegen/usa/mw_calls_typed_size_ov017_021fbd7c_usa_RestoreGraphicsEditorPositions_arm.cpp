/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpObjectNameEditor ov017_021fbd7c_usa_RestoreGraphicsEditorPositions
#define EnableButtonAndRefresh target_0200e47c
#define SetScrollValueBottom_021fb984 target_021fb984
#define RestoreFrameEditorPanel_021fd548 target_021fd548
#define SetObjectNameLabelsActive target_021fefa4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
void SetScrollValueBottom_021fb984(GraphicsTextEditor *, int), EnableButtonAndRefresh(GraphicsWidget *),
    RestoreFrameEditorPanel_021fd548(GraphicsObjectMenu *),
    SetObjectNameLabelsActive(GraphicsObjectMenu *, int);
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
  EnableButtonAndRefresh(&menu->nameEditor.buttons[0]);
  EnableButtonAndRefresh(&menu->nameEditor.buttons[1]);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_COMMIT_NAME].functionAddress,
                              target_02205524[CALLBACK_COMMIT_NAME].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->nameEditor.confirmCallback = p;
  }
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_CANCEL_NAME].functionAddress,
                              target_02205524[CALLBACK_CANCEL_NAME].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->nameEditor.cancelCallback = p;
  }
  RestoreFrameEditorPanel_021fd548(menu);
  SetObjectNameLabelsActive(menu, 1);
}
