#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void GetKeyboardResult(GraphicsTextEditor *, u8 *, int), StartMotionDelay(GraphicsTextEditor *, int),
    ResetKeyboardResult(GraphicsTextEditor *),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, u8 *, int, int, int, int, int),
    ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord);
int IsObjectAnimationNameTaken(u8 *, u8 *, int, int);
/* Returns the name of animation (object, animation). */
u8 *GetObjectArtName(u8 *, int, int);
u8 *GetMessageString(u8 *, int);
}

#define CALLBACK_FADE_TO_PAINT_SCREEN 35 /* StartFrameEditorAnimation */
#define PROMPT_NAME_TAKEN 0x100008
#define NAME_BUFFER 19                   /* 18 characters and the terminator */

/* Confirm callback of the new animation's name editor (table entry 37):
 * when no other animation of the object has the edited name, writes it
 * into the animation, clears the editor's per-frame callback and closes
 * the editor; its animation then ends in StartFrameEditorAnimation, which
 * fades to the paint screen. Otherwise shows prompt 0x100008 and resets
 * the editor. */
extern "C" void CommitNewAnimationName(GraphicsObjectMenu *menu) {
  u8 name[NAME_BUFFER];
  GetKeyboardResult(&menu->nameEditor, name, 0);
  u8 **game = &gSaveWriteRecord;
  if (!IsObjectAnimationNameTaken((*game), name, gGraphicsMenuObject, gGraphicsMenuAnimation)) {
    GetKeyboardResult(&menu->nameEditor,
                             GetObjectArtName((*game), gGraphicsMenuObject, gGraphicsMenuAnimation), 0);
    *(MemberCallbackRecord *)&menu->nameEditor.updateCallback = gNoCallback;
    StartMotionDelay(&menu->nameEditor, 8);
    MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_FADE_TO_PAINT_SCREEN];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb;
  } else {
    SizePromptToText(menu, &menu->tilemaps[2], GetMessageString(gMessageBank, PROMPT_NAME_TAKEN),
                     512, 1, 11, 12, 20);
    ShowPromptSingleA(menu, gNoCallback, gNoCallback);
    ResetKeyboardResult(&menu->nameEditor);
  }
}
