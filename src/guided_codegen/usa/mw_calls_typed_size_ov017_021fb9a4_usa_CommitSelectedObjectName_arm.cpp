/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitAnimationName ov017_021fb9a4_usa_CommitSelectedObjectName
#define gNoCallback target_020bfc00
#define gGraphicsSelectorObject target_021a2ba4
#define WriteEditedText_0203b55c target_0203b55c
#define SetAnimationCallback target_0200ee5c
#define gMessageBank target_021a2760
#define RestartControlAnimation target_0200f274
#define ResetTextEditorState target_0203b330
#define SetAnimationActive target_0200ee2c
#define PlaySoundEffect target_02005ba4
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define IsObjectAnimationNameTaken target_020318e8
#define GetObjectArtName target_02031018
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *target_021cb850; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void WriteEditedText_0203b55c(GraphicsTextEditor *, u8 *, int), RestartControlAnimation(void *, int),
    ResetTextEditorState(GraphicsTextEditor *), SetAnimationActive(GraphicsWidget *, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord), PlaySoundEffect(GraphicsSound *, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, u8 *, int, int, int, int, int);
int IsObjectAnimationNameTaken(u8 *, u8 *, int, int);
u8 *GetObjectArtName(u8 *, int, int); /* the name of an animation */
u8 *GetMessageString(u8 *, int);
}

#define CALLBACK_CLOSE_NAME_EDITOR 43 /* OpenFrameEditorObjectSelector_021fbbbc */
#define PROMPT_NAME_TAKEN 0x100008
#define SOUND_NAME_SAVED 8
#define NAME_BUFFER 19                /* 18 characters and the terminator */

/* Confirm callback of the animation name editor (table entry 94): takes
 * the edited name; when no other animation of the object has it, writes
 * it into the animation's name, closes the editor (its animation ends in
 * OpenFrameEditorObjectSelector_021fbbbc), turns off its buttons[1],
 * clears the frame panel and controlC84 callbacks and plays sound 8.
 * Otherwise shows prompt 0x100008 and resets the editor. */
extern "C" void CommitAnimationName(GraphicsObjectMenu *menu) {
  u8 name[NAME_BUFFER];
  WriteEditedText_0203b55c(&menu->nameEditor, name, 0);
  u8 **game = &target_021cb850;
  if (!IsObjectAnimationNameTaken((*game), name, gGraphicsSelectorObject, menu->animation)) {
    WriteEditedText_0203b55c(
        &menu->nameEditor,
        GetObjectArtName((*game), gGraphicsSelectorObject, menu->animation), 0);
    RestartControlAnimation(&menu->nameEditor, 8);
    MemberCallbackRecord cb = target_02205524[CALLBACK_CLOSE_NAME_EDITOR];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb;
    SetAnimationActive(&menu->nameEditor.buttons[1], 0);
    SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
    SetAnimationCallback(menu->controlC84, 0, gNoCallback);
    PlaySoundEffect(&menu->soundEffects, SOUND_NAME_SAVED);
  } else {
    SizePromptToText(menu, &menu->tilemaps[2], GetMessageString(gMessageBank, PROMPT_NAME_TAKEN),
                    512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(menu, gNoCallback, gNoCallback);
    ResetTextEditorState(&menu->nameEditor);
  }
}
