/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorTextField ov012_021e38e0_usa_OpenEditorTextField
#define SetControlVisibility target_0200ea20
#define LoadKeyboard target_0203ac8c
#define SetAnimationActive target_0200ee2c
#define ShowKeyboardRandomButton target_0203cd4c
#define SetKeyboardText target_0203b350
#define DrawEditorPromptBackground target_02038ca0
#define CloseControlIfOpen target_0200e4a4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define GetObjectName target_02030f94
#define ClearTextFieldTerminator target_020315e4
#define ResetKeyboardResult target_0203b330
#define PickRandomMessageFromBank29 target_0203a4c8
#define LoadEditorTextFieldTilemap target_021e7ae0
#define IsMicrogameObjectNameTaken target_0203187c
#define GetKeyboardResult target_0203b55c
#define DrawCommandText target_021e74ec
#define ApplyTextFieldBuffer target_02037518
#define DrawMakerGameTitle target_021e7594
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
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
extern "C" {
void LoadKeyboard(u8 *, int, int, int, int), ShowKeyboardRandomButton(u8 *, int),
    SetKeyboardText(u8 *, u8 *), DrawEditorPromptBackground(u8 *, u8 *, int),
    SetControlVisibility(u8 *, int), PickRandomMessageFromBank29(), CloseControlIfOpen(u8 *),
    LoadEditorTextFieldTilemap(u8 *);
}

#define GAME (*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET))
/* LoadKeyboard(keyboard, first character tile, cells,
 * x, y): an object name has 9 cells, the other texts 12. */
#define KEYBOARD_FIRST_TILE 880
#define OBJECT_NAME_CELLS 9
#define TEXT_CELLS 12
#define KEYBOARD_X 104
#define KEYBOARD_Y 52
/* The info text: 24 bytes at CreationHeader + 0x1C, ended at 0x34. */
#define INFO_TEXT 0x1c
#define INFO_TEXT_END 0x34
/* Callback table entries given to the keyboard. */
#define CALLBACK_TEXT_CONFIRM 60   /* CommitEditorTextField, probably */
#define CALLBACK_TEXT_CANCEL 59
#define CALLBACK_TEXT_CHANGE 58

/* Text button: opens the keyboard on the text of the tab shown (the
 * object's name, the command text, which may be blank, or the info text
 * with the random button), with the tab's prompt background and the
 * scene's confirm, cancel and change callbacks, and hides the tabs and
 * panels behind it. */
extern "C" void OpenEditorTextField(MicrogameMaker *scene) {
  scene->base.control.flags &= ~MAKER_LOCKED;
  ResetKeyboardResult((u8 *)&scene->textEditor);
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART: {
    scene->textEditor.alternateKeys = 1;
    LoadKeyboard((u8 *)&scene->textEditor, KEYBOARD_FIRST_TILE, OBJECT_NAME_CELLS, KEYBOARD_X, KEYBOARD_Y);
    scene->textEditor.allowBlank = 0;
    ShowKeyboardRandomButton((u8 *)&scene->textEditor, 0);
    SetKeyboardText((u8 *)&scene->textEditor,
                    GetObjectName(GAME, gMakerArtItem - 1));
    DrawEditorPromptBackground((u8 *)scene, (u8 *)&scene->promptImage, GetMessageString(gMessageBank, MAKER_MSG_OBJECT_NAME));
    break;
  }
  case MAKER_TAB_ASSEMBLY: {
    scene->textEditor.alternateKeys = 0;
    LoadKeyboard((u8 *)&scene->textEditor, KEYBOARD_FIRST_TILE, TEXT_CELLS, KEYBOARD_X, KEYBOARD_Y);
    scene->textEditor.allowBlank = 1;
    ShowKeyboardRandomButton((u8 *)&scene->textEditor, 0);
    SetKeyboardText((u8 *)&scene->textEditor,
                    ClearTextFieldTerminator(GAME));
    DrawEditorPromptBackground((u8 *)scene, (u8 *)&scene->promptImage, GetMessageString(gMessageBank, MAKER_MSG_COMMAND));
    break;
  }
  case MAKER_TAB_INFO: {
    scene->textEditor.alternateKeys = 0;
    LoadKeyboard((u8 *)&scene->textEditor, KEYBOARD_FIRST_TILE, TEXT_CELLS, KEYBOARD_X, KEYBOARD_Y);
    scene->textEditor.allowBlank = 0;
    ShowKeyboardRandomButton((u8 *)&scene->textEditor, 1);
    u8 *data = GAME;
    data[INFO_TEXT_END] = 0;
    SetKeyboardText((u8 *)&scene->textEditor, data + INFO_TEXT);
    DrawEditorPromptBackground((u8 *)scene, (u8 *)&scene->promptImage, GetMessageString(gMessageBank, MAKER_MSG_GAME_TITLE));
    break;
  }
  }
  SetControlVisibility((u8 *)&scene->textEditor, 1);
  MemberCallbackRecord cb0 = gMakerCallbacks[CALLBACK_TEXT_CONFIRM];
  cb0.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->textEditor.onConfirm = cb0;
  MemberCallbackRecord cb1 = gMakerCallbacks[CALLBACK_TEXT_CANCEL];
  cb1.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->textEditor.onCancel = cb1;
  MemberCallbackRecord cb2 = gMakerCallbacks[CALLBACK_TEXT_CHANGE];
  cb2.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&scene->textEditor.onChange = cb2;
  *(void (**)())&scene->textEditor.randomText = PickRandomMessageFromBank29;
  CloseControlIfOpen((u8 *)&scene->textEditor.okButton);
  CloseControlIfOpen((u8 *)&scene->textEditor.cancelButton);
  CloseControlIfOpen((u8 *)&scene->textEditor.randomButton);
  SetAnimationActive((u8 *)&scene->textEditor.okButton, 1);
  SetAnimationActive((u8 *)&scene->textEditor.cancelButton, 1);
  SetAnimationActive((u8 *)&scene->textEditor.randomButton, 1);
  LoadEditorTextFieldTilemap((u8 *)scene);
  SetControlVisibility((u8 *)&scene->tabGroup, 0);
  SetControlVisibility((u8 *)&scene->artList, 0);
  SetControlVisibility((u8 *)&scene->assemblyList, 0);
  SetControlVisibility((u8 *)&scene->infoList, 0);
  SetControlVisibility((u8 *)&scene->lengthPicker, 0);
  SetControlVisibility((u8 *)&scene->gameButtonList, 0);
  SetControlVisibility((u8 *)&scene->newPartPanel, 0);
  SetControlVisibility((u8 *)&scene->partPanel, 0);
  SetControlVisibility((u8 *)&scene->objectPanel, 0);
  scene->gameButtonList.flags |= MAKER_LOCKED;
}
