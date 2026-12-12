/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitNewAnimationName ov017_021fc184_usa_SaveEditedObjectName
#define gNoCallback target_020bfc00
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define WriteEditedText_0203b55c target_0203b55c
#define gMessageBank target_021a2760
#define RestartControlAnimation target_0200f274
#define ResetTextEditorState target_0203b330
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define IsObjectAnimationNameTaken target_020318e8
#define GetObjectArtName target_02031018
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *target_021cb850; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void WriteEditedText_0203b55c(GraphicsTextEditor *, u8 *, int), RestartControlAnimation(GraphicsTextEditor *, int),
    ResetTextEditorState(GraphicsTextEditor *),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, u8 *, int, int, int, int, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord);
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
  WriteEditedText_0203b55c(&menu->nameEditor, name, 0);
  u8 **game = &target_021cb850;
  if (!IsObjectAnimationNameTaken((*game), name, gGraphicsMenuObject, gGraphicsMenuAnimation)) {
    WriteEditedText_0203b55c(&menu->nameEditor,
                             GetObjectArtName((*game), gGraphicsMenuObject, gGraphicsMenuAnimation), 0);
    *(MemberCallbackRecord *)&menu->nameEditor.updateCallback = gNoCallback;
    RestartControlAnimation(&menu->nameEditor, 8);
    MemberCallbackRecord cb = target_02205524[CALLBACK_FADE_TO_PAINT_SCREEN];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb;
  } else {
    SizePromptToText(menu, &menu->tilemaps[2], GetMessageString(gMessageBank, PROMPT_NAME_TAKEN),
                     512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(menu, gNoCallback, gNoCallback);
    ResetTextEditorState(&menu->nameEditor);
  }
}
