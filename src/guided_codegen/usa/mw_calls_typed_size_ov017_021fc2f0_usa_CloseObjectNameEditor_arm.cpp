/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelNewAnimationName ov017_021fc2f0_usa_CloseObjectNameEditor
#define gNoCallback target_020bfc00
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsObjectExisted target_021a2c68
#define gSaveManagerHigh target_021cad24
#define ClearObjectAnimationEntry target_0203039c
#define RestartControlAnimation target_0200f274
#define ResetAnimationIfActive target_0200e460
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsObjectExisted; /* 1: the object existed before, 0: created on entry */
extern GraphicsAppState gSaveManagerHigh;
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void ClearObjectAnimationEntry(u8 *, int, int), RestartControlAnimation(GraphicsTextEditor *, int),
    SetAnimationActive(GraphicsWidget *, int), ResetAnimationIfActive(GraphicsWidget *),
    SetAnimationCallback(void *, int, MemberCallbackRecord);
}

/* Entries of the callback table. */
#define CALLBACK_OPEN_OBJECT_SCREEN 33 /* OpenObjectFrameEditor */
#define CALLBACK_OPEN_SIZE_PICKER 34   /* ClearFlagAndRefresh_021fc49c */

/* Cancel callback of the new animation's name editor (table entry 36):
 * deletes the new animation and closes the editor. For a new object its
 * animation ends in ClearFlagAndRefresh_021fc49c, back to the object size
 * picker; for an object that existed before it ends in
 * OpenObjectFrameEditor, back to the object screen, after turning off the
 * editor's buttons[0] and restarting the create button. Clears the
 * callbacks of controlC84 and the cost display. */
extern "C" void CancelNewAnimationName(GraphicsObjectMenu *menu) {
  ClearObjectAnimationEntry(gSaveManagerHigh.game, gGraphicsMenuObject, gGraphicsMenuAnimation);
  *(MemberCallbackRecord *)&menu->nameEditor.updateCallback = gNoCallback;
  RestartControlAnimation(&menu->nameEditor, 8);
  if (!gGraphicsObjectExisted) {
    MemberCallbackRecord cb0 = target_02205524[CALLBACK_OPEN_SIZE_PICKER];
    cb0.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb0;
  } else {
    MemberCallbackRecord cb1 = target_02205524[CALLBACK_OPEN_OBJECT_SCREEN];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb1;
    SetAnimationActive(&menu->nameEditor.buttons[0], 0);
    SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CREATE], 0);
    ResetAnimationIfActive(&menu->menuButtons[MENU_BUTTON_CREATE]);
    SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CREATE], 1);
  }
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
}
