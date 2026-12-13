/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditorTextField ov012_021e3c60_usa_CommitEditorTextField
#define GetKeyboardResult target_0203b55c
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define IsMicrogameObjectNameTaken target_0203187c
#define GetObjectName target_02030f94
#define ClearTextFieldTerminator target_020315e4
#define DrawCommandText target_021e74ec
#define ApplyTextFieldBuffer target_02037518
#define DrawMakerGameTitle target_021e7594
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ResetKeyboardResult target_0203b330
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern int gMakerArtItem;
extern u8 gSaveManagerHigh[];
extern MemberCallbackRecord gMakerCallbacks[];
int IsMicrogameObjectNameTaken(u8 *, u8 *, int);
u8 *GetObjectName(u8 *, int), *ClearTextFieldTerminator(u8 *);
void GetKeyboardResult(u8 *, u8 *, int), DrawCommandText(u8 *),
    ApplyTextFieldBuffer(u8 *), DrawMakerGameTitle(u8 *), RestartControlAnimation(u8 *, int),
    SetAnimationActive(u8 *, int), PlaySoundEffect(u8 *, int),
    ResetKeyboardResult(u8 *);
}

#define GAME (*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET))
#define INFO_TEXT 0x1c
#define INFO_TEXT_END 0x34
/* Callback table entry run when the keyboard has closed (byte offset
 * 0x1C8). */
#define CALLBACK_KEYBOARD_CLOSED 57
#define PROMPT_TEXT_TILE 608
/* The info text's label (fadeWidgets[1]). */
#define INFO_LABEL 1

/* Keyboard confirm callback: refuses an object name another object
 * already has (the "name taken" prompt, and the keyboard stays open).
 * Otherwise writes the text into the game (the object's name, the command
 * text and its sprites, or the info text and its label), closes the
 * keyboard (callback 57 when it is gone), stops the cancel and random
 * buttons, the base widget and the object name animations
 * and plays MAKER_SOUND_TEXT_DONE. */
extern "C" void CommitEditorTextField(MicrogameMaker *scene) {
  u8 name[25];
  GetKeyboardResult((u8 *)&scene->textEditor, name, 0);
  if (scene->tabGroup.selected != MAKER_TAB_ART ||
      !IsMicrogameObjectNameTaken(GAME, name,
                       gMakerArtItem - 1)) {
    switch (scene->tabGroup.selected) {
    case MAKER_TAB_ART:
      GetKeyboardResult((u8 *)&scene->textEditor,
                      GetObjectName(GAME, gMakerArtItem - 1),
                      0);
      break;
    case MAKER_TAB_ASSEMBLY:
      GetKeyboardResult((u8 *)&scene->textEditor,
                      ClearTextFieldTerminator(GAME), 0);
      DrawCommandText((u8 *)scene);
      break;
    case MAKER_TAB_INFO: {
      u8 *data = GAME;
      data[INFO_TEXT_END] = 0;
      GetKeyboardResult((u8 *)&scene->textEditor, data + INFO_TEXT, 0);
      ApplyTextFieldBuffer((u8 *)&scene->fadeWidgets[INFO_LABEL]);
      DrawMakerGameTitle((u8 *)scene);
      break;
    }
    }
    RestartControlAnimation((u8 *)&scene->textEditor, MAKER_ANIMATION_CLOSE);
    MemberCallbackRecord cb = gMakerCallbacks[CALLBACK_KEYBOARD_CLOSED];
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->textEditor.list.done = cb;
    SetAnimationActive((u8 *)&scene->textEditor.cancelButton, 0);
    SetAnimationActive((u8 *)&scene->textEditor.randomButton, 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    SetAnimationActive((u8 *)&scene->objectNameList, 0);
    PlaySoundEffect(scene->sound, MAKER_SOUND_TEXT_DONE);
  } else {
    SizePromptToText((u8 *)scene, (u8 *)&scene->errorPromptTiles, GetMessageString(gMessageBank, MAKER_MSG_NAME_TAKEN),
                    PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
    ShowPromptSingleA((u8 *)scene, gNoCallback, gNoCallback);
    ResetKeyboardResult((u8 *)&scene->textEditor);
  }
}
