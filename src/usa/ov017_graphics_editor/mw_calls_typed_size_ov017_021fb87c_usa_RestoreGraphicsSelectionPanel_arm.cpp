/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationNameEditor ov017_021fb87c_usa_RestoreGraphicsSelectionPanel
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gGraphicsSelectorObject target_021a2ba4
#define SetKeyboardPage target_0203b2b8
#define ResetKeyboardResult target_0203b330
#define SetKeyboardText target_0203b350
#define SetScrollValueBottom_021fb984 target_021fb984
#define ShowArtNameScreen target_021fd698
#define GetObjectArtName target_02031018
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
void SetKeyboardPage(GraphicsTextEditor *, int), ResetKeyboardResult(GraphicsTextEditor *),
    SetKeyboardText(GraphicsTextEditor *, u8 *), JumpObjectMotionToForwardEnd(GraphicsWidget *),
    SetMotionReverse(GraphicsWidget *, int), SetScrollValueBottom_021fb984(GraphicsTextEditor *, int),
    ShowArtNameScreen(GraphicsObjectMenu *, int);
u8 *GetObjectArtName(u8 *, int, int); /* the name of an animation */
}

/* Entries of the callback table. */
#define CALLBACK_CANCEL_NAME 44 /* PositionGraphicsPanel */
#define CALLBACK_COMMIT_NAME 94 /* CommitSelectedObjectName */

/* Opens the name editor on the chosen animation's name (table entry 71,
 * the end callback of the rename button): clears the busy flag, resets
 * the editor, closes and turns on its two buttons, starts it on the
 * animation name with CommitSelectedObjectName to confirm and
 * PositionGraphicsPanel to cancel, and shows the frame editor panel. */
extern "C" void OpenAnimationNameEditor(GraphicsObjectMenu *menu) {
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  SetKeyboardPage(&menu->nameEditor, 0);
  ResetKeyboardResult(&menu->nameEditor);
  SetScrollValueBottom_021fb984(&menu->nameEditor, 2);
  JumpObjectMotionToForwardEnd(&menu->nameEditor.buttons[0]);
  JumpObjectMotionToForwardEnd(&menu->nameEditor.buttons[1]);
  SetMotionReverse(&menu->nameEditor.buttons[0], 1);
  SetMotionReverse(&menu->nameEditor.buttons[1], 1);
  SetKeyboardText(&menu->nameEditor,
                  GetObjectArtName(gSaveManagerHigh.game, gGraphicsSelectorObject,
                                  menu->animation));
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
  ShowArtNameScreen(menu, 0);
}
