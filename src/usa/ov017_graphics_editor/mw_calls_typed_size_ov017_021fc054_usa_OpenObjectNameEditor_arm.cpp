/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenNewAnimationNameEditor ov017_021fc054_usa_OpenObjectNameEditor
#define SetScrollValueBottom_021fb984 target_021fb984
#define JumpObjectMotionForward target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gGraphicsObjectExisted target_021a2c68
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define gSaveManagerHigh target_021cad24
#define GetObjectArtName target_02031018
#define ResetKeyboardResult target_0203b330
#define JumpObjectMotionToStart target_0200e47c
#define SetKeyboardTypedText target_0203b390
#define ShowGraphicsFrameEditorPanel_021fd698 target_021fd698
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
/* 021a2c68: 1 when the object screen edits an object that already
 * existed, 0 for an object created on entry (ChooseCreationMenuDestination). */
extern int gGraphicsObjectExisted;
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern GraphicsAppState gSaveManagerHigh;
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
/* Returns the name of animation (object, animation). */
u8 *GetObjectArtName(u8 *, int, int);
void ResetKeyboardResult(GraphicsTextEditor *), SetScrollValueBottom_021fb984(GraphicsTextEditor *, int),
    JumpObjectMotionForward(GraphicsWidget *), SetMotionReverse(GraphicsWidget *, int),
    JumpObjectMotionToStart(GraphicsWidget *), SetKeyboardTypedText(GraphicsTextEditor *, u8 *),
    ShowGraphicsFrameEditorPanel_021fd698(GraphicsObjectMenu *, int);
}

/* Entries of the callback table. */
#define CALLBACK_CANCEL_NAME 36 /* CloseObjectNameEditor */
#define CALLBACK_COMMIT_NAME 37 /* SaveEditedObjectName */

/* Animation end callback (table entry 28) after the cost of a new
 * animation was counted: opens the name editor on the new animation's
 * name, with SaveEditedObjectName to confirm and CloseObjectNameEditor to
 * cancel. For an object that already existed both editor buttons are
 * opened and the button icon is 2; for a new object only buttons[1] is
 * enabled and the icon is 4. */
extern "C" void OpenNewAnimationNameEditor(GraphicsObjectMenu *menu) {
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  ResetKeyboardResult(&menu->nameEditor);
  if (gGraphicsObjectExisted == 1) {
    SetScrollValueBottom_021fb984(&menu->nameEditor, 2);
    JumpObjectMotionForward(&menu->nameEditor.buttons[0]);
    SetMotionReverse(&menu->nameEditor.buttons[0], 1);
    JumpObjectMotionForward(&menu->nameEditor.buttons[1]);
    SetMotionReverse(&menu->nameEditor.buttons[1], 1);
  } else {
    SetScrollValueBottom_021fb984(&menu->nameEditor, 4);
    JumpObjectMotionToStart(&menu->nameEditor.buttons[1]);
  }
  SetKeyboardTypedText(&menu->nameEditor,
                         GetObjectArtName(gSaveManagerHigh.game, gGraphicsMenuObject, gGraphicsMenuAnimation));
  menu->nameEditor.timer = 0;
  MemberCallbackRecord commit = target_02205524[CALLBACK_COMMIT_NAME];
  commit.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->nameEditor.confirmCallback = commit;
  MemberCallbackRecord cancel = target_02205524[CALLBACK_CANCEL_NAME];
  cancel.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->nameEditor.cancelCallback = cancel;
  ShowGraphicsFrameEditorPanel_021fd698(menu, 0);
}
