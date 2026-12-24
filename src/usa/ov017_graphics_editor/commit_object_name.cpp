#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void GetKeyboardResult(GraphicsTextEditor *, u8 *, int), StartMotionDelay(void *, int),
    ResetKeyboardResult(GraphicsTextEditor *), SetMotionReverse(GraphicsWidget *, int),
    PlayMotionWithCallback(void *, int, MemberCallbackRecord),
    ShowObjectNameLabel(GraphicsObjectMenu *), SlideObjectNameLabel(GraphicsObjectMenu *, int),
    ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, u8 *, int, int, int, int, int);
int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
/* Returns the object's name (and terminates it). */
u8 *GetObjectName(u8 *, int);
u8 *GetMessageString(u8 *, int);
}

#define CALLBACK_CLOSE_NAME_EDITOR 39 /* ClearFlagAndRefresh_021fc49c */
#define PROMPT_NAME_TAKEN 0x100009
#define NAME_BUFFER 19                /* 18 characters and the terminator */

/* Confirm callback of the object name editor (table entry 41): takes the
 * edited name; when no other object of the microgame has it, clears
 * objectSize, writes the name into the object, closes the editor (its
 * animation ends in ClearFlagAndRefresh_021fc49c), turns off its
 * buttons[1], clears controlC84's callback and refreshes the controls.
 * Otherwise shows prompt 0x100009 and resets the editor. */
extern "C" void CommitObjectName(GraphicsObjectMenu *menu) {
  u8 name[NAME_BUFFER];
  GetKeyboardResult(&menu->nameEditor, name, 0);
  u8 **game = &gSaveWriteRecord;
  if (!IsMicrogameObjectNameTaken((*game), name, gGraphicsMenuObject)) {
    menu->objectSize = 0;
    GetKeyboardResult(&menu->nameEditor, GetObjectName((*game), gGraphicsMenuObject), 0);
    StartMotionDelay(&menu->nameEditor, 8);
    MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_CLOSE_NAME_EDITOR];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb;
    SetMotionReverse(&menu->nameEditor.buttons[1], 0);
    PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
    ShowObjectNameLabel(menu);
    SlideObjectNameLabel(menu, 0);
  } else {
    SizePromptToText(menu, &menu->tilemaps[2], GetMessageString(gMessageBank, PROMPT_NAME_TAKEN),
                    512, 1, 11, 12, 20);
    ShowPromptSingleA(menu, gNoCallback, gNoCallback);
    ResetKeyboardResult(&menu->nameEditor);
  }
}
