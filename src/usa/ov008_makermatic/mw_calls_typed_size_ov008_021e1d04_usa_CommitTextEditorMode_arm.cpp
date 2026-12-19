/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmMakerName ov008_021e1d04_usa_CommitTextEditorMode
#define SetMotionReverse target_0200ee2c
#define gWorkCreation target_021b5d24
#define GetKeyboardResult target_0203b55c
#define gNoCallback target_020bfc00
#define StartDisplayFade target_02012198
#define MI_CpuCopy8 target_020956d8
#define gMessageBank target_021a2760
#define gSaveWriteRecord target_021cb850
#define gSaveBrand target_021a2d4c
#define gPlayerName target_021a2d5f
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define IsKeyboardTextBlank target_0203cd60
#define ResetKeyboardResult target_0203b330
#define StartMotionDelay target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
/* SaveManagerHigh.writeRecord (wwdiy/save.h). */
extern u8 *gSaveWriteRecord;
/* SaveRecord.brand and playerName: see HandleNameEntrySaveAction. */
extern u8 gSaveBrand[], gPlayerName[];
/* gSaveManager.workBuffers[1] and its title (+0x1C). */
extern u8 gWorkCreation[], target_021b5d40[];
int GetMessageString(u8 *, int);
void SizePromptToText(MakerMatic *, BgLayer *, int, int, int, int, int, int);
void ShowPromptSingleA(MakerMatic *, SceneCallback, SceneCallback);
int IsKeyboardTextBlank(Keyboard *);
void GetKeyboardResult(Keyboard *, u8 *, int), ResetKeyboardResult(Keyboard *),
    StartMotionDelay(void *, int), SetMotionReverse(void *, int),
    StartDisplayFade(SceneFade *, int, int, int, int), MI_CpuCopy8(u8 *, u8 *, int);
}
#define CREATION_TITLE_END 0x34
#define HEADER_TEXT35 0x35
#define HEADER_TEXT48 0x48
#define HEADER_TEXT_LENGTH 19

/* The keyboard's OK (MAKERMATIC_CB_NAME_CONFIRM). A blank name gets "Input
 * something. Anything." and the keyboard is reset. Otherwise the name is
 * written as the title of the creation in workBuffers[1]; a game then
 * hides the keyboard (8 frames) and opens the length screen
 * (MAKERMATIC_CB_OPEN_LENGTH), a record or comic fades out into its maker.
 * The save's two names are copied into the creation as well. */
extern "C" void ConfirmMakerName(MakerMatic *scene) {
  if (IsKeyboardTextBlank(&scene->keyboard)) {
    SizePromptToText(scene, &scene->windowFrames[2], GetMessageString(gMessageBank, MAKERMATIC_MSG_BLANK_NAME),
                    MAKERMATIC_PROMPT_WIDTH, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND,
                    MAKERMATIC_PROMPT_ROW);
    ShowPromptSingleA(scene, gNoCallback, gNoCallback);
    ResetKeyboardResult(&scene->keyboard);
  } else {
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME: {
      gWorkCreation[CREATION_TITLE_END] = 0;
      GetKeyboardResult(&scene->keyboard, target_021b5d40, 0);
      StartMotionDelay(&scene->keyboard, 8);
      SceneCallback callback = gMakerMaticCallbacks[MAKERMATIC_CB_OPEN_LENGTH];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->keyboard.list.done = callback;
      SetMotionReverse(&scene->keyboard.cancelButton, 0);
      SetMotionReverse(&scene->keyboard.randomButton, 0);
      MAKERMATIC_WIDGET0_ACTIVE_BYTE(scene) &= ~MAKERMATIC_ACTIVE_BIT;
      SetMotionReverse(&scene->slotButtons[MAKERMATIC_SLOT_OK], 1);
      SetMotionReverse(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL], 1);
      break;
    }
    case MAKERMATIC_KIND_RECORD: {
      gWorkCreation[CREATION_TITLE_END] = 0;
      GetKeyboardResult(&scene->keyboard, target_021b5d40, 0);
      StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
      SceneCallback callback = gMakerMaticCallbacks[MAKERMATIC_CB_OPEN_RECORD_MAKER];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->fade.done = callback;
      break;
    }
    case MAKERMATIC_KIND_COMIC: {
      gWorkCreation[CREATION_TITLE_END] = 0;
      GetKeyboardResult(&scene->keyboard, target_021b5d40, 0);
      StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
      SceneCallback callback = gMakerMaticCallbacks[MAKERMATIC_CB_OPEN_COMIC_MAKER];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->fade.done = callback;
      break;
    }
    }
    u8 **const writeRecord = &gSaveWriteRecord;
    u8 *creation = *writeRecord;
    creation[HEADER_TEXT35 + HEADER_TEXT_LENGTH - 1] = 0;
    MI_CpuCopy8(gSaveBrand, creation + HEADER_TEXT35, HEADER_TEXT_LENGTH);
    creation = *writeRecord;
    creation[HEADER_TEXT48 + HEADER_TEXT_LENGTH - 1] = 0;
    MI_CpuCopy8(gPlayerName, creation + HEADER_TEXT48, HEADER_TEXT_LENGTH);
  }
}
