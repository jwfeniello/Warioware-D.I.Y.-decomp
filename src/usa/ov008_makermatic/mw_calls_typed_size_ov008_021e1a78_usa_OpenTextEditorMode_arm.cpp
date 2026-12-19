/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerNameEntry ov008_021e1a78_usa_OpenTextEditorMode
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define GetMessageString target_0200c3cc
#define LoadMakerNameEntryBackgrounds target_021e2ea0
#define ResetKeyboardResult target_0203b330
#define SetKeyboardPage target_0203b2b8
#define SetKeyboardOriginalText target_0203b390
#define ShowKeyboardRandomButton target_0203cd4c
#define PickRandomMessageFromBank29 target_0203a4c8
#define PickRandomMessageFromBank30 target_0203a588
#define PickRandomComicTitle target_0203a648
#define DrawPromptTextLayer target_02038ca0
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gMessageBank[];
extern u8 gSaveManagerHigh[];
int GetMessageString(u8 *, int);
void LoadMakerNameEntryBackgrounds(MakerMatic *), SetControlVisibility(void *, int),
    JumpObjectMotionToForwardEnd(void *), SetMotionReverse(void *, int), ResetKeyboardResult(Keyboard *),
    SetKeyboardPage(Keyboard *, int), SetKeyboardOriginalText(Keyboard *, u8 *),
    ShowKeyboardRandomButton(Keyboard *, int), PickRandomMessageFromBank29(), PickRandomMessageFromBank30(),
    PickRandomComicTitle(), DrawPromptTextLayer(MakerMatic *, CanvasSurface *, int);
}
#define HIGH_WRITE_RECORD 0xb2c   /* SaveManagerHigh.writeRecord (wwdiy/save.h) */
/* The creation's title (RecordFile.title of wwdiy/record_player.h): 24
 * bytes from 0x1C, the byte at 0x34 cleared first. */
#define CREATION_TITLE 0x1c
#define CREATION_TITLE_END 0x34

/* Opens the name entry (MAKERMATIC_CB_OPEN_NAME_ENTRY): unlocks input,
 * loads the kind's keyboard backgrounds, hides the slot and length screens
 * and the slot buttons, and shows the keyboard (full layout, the random
 * button shown) on the title of the creation in writeRecord. OK runs
 * MAKERMATIC_CB_NAME_CONFIRM, cancel MAKERMATIC_CB_NAME_CANCEL; the random
 * button picks a name from bank 29, 30 or 31 by kind (MesgGName, MesgRName,
 * MesgMName). Asks "Name the game." (by kind). */
extern "C" void OpenMakerNameEntry(MakerMatic *scene) {
  scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  LoadMakerNameEntryBackgrounds(scene);
  SetControlVisibility(&scene->slotList, 0);
  SetControlVisibility(&scene->lengthList, 0);
  SetControlVisibility(&scene->shortList, 0);
  SetControlVisibility(&scene->longList, 0);
  JumpObjectMotionToForwardEnd(&scene->slotButtons[MAKERMATIC_SLOT_OK]);
  JumpObjectMotionToForwardEnd(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL]);
  SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_NEW], 0);
  SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 0);
  scene->lengthList.done = gNoCallback;
  scene->lengthList.step = gNoCallback;
  ResetKeyboardResult(&scene->keyboard);
  SetKeyboardPage(&scene->keyboard, KEYBOARD_LAYOUT_FULL);
  u8 *creation = *(u8 **)(gSaveManagerHigh + HIGH_WRITE_RECORD);
  creation[CREATION_TITLE_END] = 0;
  SetKeyboardOriginalText(&scene->keyboard, creation + CREATION_TITLE);
  ShowKeyboardRandomButton(&scene->keyboard, 1);
  SetControlVisibility(&scene->keyboard, 1);
  SceneCallback onConfirm = gMakerMaticCallbacks[MAKERMATIC_CB_NAME_CONFIRM];
  onConfirm.adjust -= SCENE_CALLBACK_ADJUST;
  scene->keyboard.onConfirm = onConfirm;
  SceneCallback onCancel = gMakerMaticCallbacks[MAKERMATIC_CB_NAME_CANCEL];
  onCancel.adjust -= SCENE_CALLBACK_ADJUST;
  scene->keyboard.onCancel = onCancel;
  JumpObjectMotionToForwardEnd(&scene->keyboard.okButton);
  SetMotionReverse(&scene->keyboard.okButton, 1);
  JumpObjectMotionToForwardEnd(&scene->keyboard.cancelButton);
  SetMotionReverse(&scene->keyboard.cancelButton, 1);
  JumpObjectMotionToForwardEnd(&scene->keyboard.randomButton);
  SetMotionReverse(&scene->keyboard.randomButton, 1);
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    *(void (**)())&scene->keyboard.randomText = PickRandomMessageFromBank29;
    break;
  case MAKERMATIC_KIND_RECORD:
    *(void (**)())&scene->keyboard.randomText = PickRandomMessageFromBank30;
    break;
  case MAKERMATIC_KIND_COMIC:
    *(void (**)())&scene->keyboard.randomText = PickRandomComicTitle;
    break;
  }
  DrawPromptTextLayer(scene, &scene->messageImage,
                  GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_NAME));
}
