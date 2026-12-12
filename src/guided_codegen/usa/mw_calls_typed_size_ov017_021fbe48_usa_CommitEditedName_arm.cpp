/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitObjectName ov017_021fbe48_usa_CommitEditedName
#define gNoCallback target_020bfc00
#define gGraphicsMenuObject target_021a2c64
#define WriteEditedText_0203b55c target_0203b55c
#define gMessageBank target_021a2760
#define RestartControlAnimation target_0200f274
#define ResetTextEditorState target_0203b330
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define ShowObjectNameLabel target_021fdc98
#define SetObjectNameLabelsActive target_021fefa4
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define IsMicrogameObjectNameTaken target_0203187c
#define GetObjectName target_02030f94
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *target_021cb850; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void WriteEditedText_0203b55c(GraphicsTextEditor *, u8 *, int), RestartControlAnimation(void *, int),
    ResetTextEditorState(GraphicsTextEditor *), SetAnimationActive(GraphicsWidget *, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    ShowObjectNameLabel(GraphicsObjectMenu *), SetObjectNameLabelsActive(GraphicsObjectMenu *, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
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
  WriteEditedText_0203b55c(&menu->nameEditor, name, 0);
  u8 **game = &target_021cb850;
  if (!IsMicrogameObjectNameTaken((*game), name, gGraphicsMenuObject)) {
    menu->objectSize = 0;
    WriteEditedText_0203b55c(&menu->nameEditor, GetObjectName((*game), gGraphicsMenuObject), 0);
    RestartControlAnimation(&menu->nameEditor, 8);
    MemberCallbackRecord cb = target_02205524[CALLBACK_CLOSE_NAME_EDITOR];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->nameEditor.callback = cb;
    SetAnimationActive(&menu->nameEditor.buttons[1], 0);
    SetAnimationCallback(menu->controlC84, 0, gNoCallback);
    ShowObjectNameLabel(menu);
    SetObjectNameLabelsActive(menu, 0);
  } else {
    SizePromptToText(menu, &menu->tilemaps[2], GetMessageString(gMessageBank, PROMPT_NAME_TAKEN),
                    512, 1, 11, 12, 20);
    ConfigurePromptWindow_02038514(menu, gNoCallback, gNoCallback);
    ResetTextEditorState(&menu->nameEditor);
  }
}
