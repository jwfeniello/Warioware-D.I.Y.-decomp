/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSceneTextEditor_021e1af8 ov013_021e1af8_usa_OpenSceneTextEditor
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gRecordHomeFolder target_021e4224
#define str_RTHBName_NSCR target_021e42d8
#define PickRandomMessageFromBank30 target_0203a588
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define SetKeyboardText target_0203b350
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define DrawPromptTextLayer target_02038ca0
#define gBgLayers target_021a0ad0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gRecordHomeFolder[];   /* "Menu/RTH" */
extern u8 str_RTHBName_NSCR[];   /* "RTHBName.NSCR" */
extern SceneCallback gRecordHomeHandlers[];
void PickRandomMessageFromBank30(unsigned char *), ResetKeyboardResult(Keyboard *),
    LoadKeyboard(Keyboard *, int, int, int, int), ShowKeyboardRandomButton(Keyboard *, int),
    SetKeyboardText(Keyboard *, char *), SetControlVisibility(void *, int),
    JumpObjectMotionToForwardEnd(MenuSprite *), SetMotionReverse(MenuSprite *, int), SetRomDirectory(u8 *),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), DrawPromptTextLayer(u8 *, CanvasSurface *, int);
}

/* The title's last byte: the title is at most 24 bytes. */
#define TITLE_END 24

/* Opens the keyboard on the record's title (HOME_HANDLER_OPEN_KEYBOARD,
 * after the title page's button): unlocks the scene's control, sets the
 * keyboard up with its random button (random titles from message bank 30)
 * and the handlers for OK and cancel, enables its three buttons, shows
 * the name background on main BG0, hides the screen's lists and shows
 * "Name the record." in the prompt window. */
extern "C" void OpenSceneTextEditor_021e1af8(RecordHome *home) {
  home->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  ResetKeyboardResult(&home->keyboard);
  LoadKeyboard(&home->keyboard, 880, 12, 104, 52);
  ShowKeyboardRandomButton(&home->keyboard, 1);
  home->keyboard.randomText = PickRandomMessageFromBank30;
  RecordFile *record = (RecordFile *)gSaveManagerHigh.writeRecord;
  record->title[TITLE_END] = 0;
  SetKeyboardText(&home->keyboard, record->title);
  SetControlVisibility(&home->keyboard, 1);
  SceneCallback onConfirm = gRecordHomeHandlers[HOME_HANDLER_NAME_CONFIRMED];
  onConfirm.adjust -= SCENE_CALLBACK_ADJUST;
  home->keyboard.onConfirm = onConfirm;
  SceneCallback onCancel = gRecordHomeHandlers[HOME_HANDLER_NAME_CANCELLED];
  onCancel.adjust -= SCENE_CALLBACK_ADJUST;
  home->keyboard.onCancel = onCancel;
  JumpObjectMotionToForwardEnd(&home->keyboard.okButton);
  JumpObjectMotionToForwardEnd(&home->keyboard.cancelButton);
  JumpObjectMotionToForwardEnd(&home->keyboard.randomButton);
  SetMotionReverse(&home->keyboard.okButton, 1);
  SetMotionReverse(&home->keyboard.cancelButton, 1);
  SetMotionReverse(&home->keyboard.randomButton, 1);
  SetRomDirectory(gRecordHomeFolder);
  LoadScreenTilemap(gBgLayers, str_RTHBName_NSCR, 0, 0);
  SetControlVisibility(&home->pageTabGroup, 0);
  SetControlVisibility(&home->menuList, 0);
  SetControlVisibility(&home->barList, 0);
  SetControlVisibility(&home->titleList, 0);
  SetControlVisibility(&home->makeList, 0);
  SetControlVisibility(&home->editList, 0);
  SetControlVisibility(&home->nameList, 0);
  DrawPromptTextLayer((u8 *)home, &home->windowImage, GetMessageString(gMessageBank, RECORD_HOME_MSG_NAME));
}
