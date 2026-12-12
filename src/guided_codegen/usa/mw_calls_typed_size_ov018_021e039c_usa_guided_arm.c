/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundEditorScene_021e039c ov018_021e039c_usa_guided
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define InitSoundHandle target_02005b54
#define SetFields70And74 target_02004f40
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructDerivedObject target_02011b58
#define InitCallbackWidget target_02011bc0
#define DestructWidget_020129c0 target_020129c0
#define gKeyInput target_020c975c
#define ConstructResourceHandle target_0200138c
#define DestroySoundHandle target_02005b70
#define ConstructSpriteObject target_020119c8
#define ConstructListControl target_02011f90
#define DestructWidget_02012968 target_02012968
#define ConstructMenuWidget target_02012a90
#define InitWidgetArray target_0201683c
#define InitAudioStreamFields target_02016fac
#define ConstructWaveChannel target_020184f8
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define InitializeSongGenerator target_021f7b48
#define ConstructSoundMenuControl_021de6f0 target_021de6f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

M2C_UNK ConstructResourceHandle();
M2C_UNK SetFields70And74();
M2C_UNK InitSoundHandle();
M2C_UNK DestroySoundHandle();
M2C_UNK ConstructSceneControlBase();
M2C_UNK ConstructWidget_0200dcd0();
M2C_UNK ConstructMenuControlBaseB();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK ConstructSpriteObject();
M2C_UNK ConstructDerivedObject();
M2C_UNK InitCallbackWidget();
M2C_UNK ConstructListControl();
M2C_UNK DestructWidget_02012898();
M2C_UNK DestructWidget_02012968();
M2C_UNK DestructWidget_020129c0();
M2C_UNK ConstructMenuWidget();
M2C_UNK InitWidgetArray();
M2C_UNK InitAudioStreamFields();
M2C_UNK ConstructWaveChannel();
M2C_UNK ConstructTempoTiming();
M2C_UNK ConstructSceneBase();
M2C_UNK ConstructSceneTextWidget();
M2C_UNK InitPromptSprite();
M2C_UNK InitializeSongGenerator();
extern M2C_UNK gKeyInput;
extern M2C_UNK target_02207d8c;
extern M2C_UNK target_02207f6c; /* vtable at 0 */
extern M2C_UNK target_02207fcc; /* vtable at 0x38 */
extern M2C_UNK target_0220803c; /* vtable at 0x30548 */
extern s32 ConstructSoundMenuControl_021de6f0();
typedef M2C_UNK Function();
void ConstructArrayElements(void *, unsigned, unsigned, Function *, Function *);

#define WIDGET_SIZE 0x170
#define BUTTON_SIZE 0x174

/* Constructor of the note editor scene: builds every member in layout
 * order (the reverse of DestructSoundEditorScene), sets the three vtables,
 * then clears the handles and the editing state; drawStep,
 * lastTouchedNote and selectTrack start at -1 and the clipboard is empty.
 * Ends with SetFields70And74(&gKeyInput, 12, 1). */
NoteEditor *ConstructSoundEditorScene_021e039c(NoteEditor *editor)
{
  s32 step;
  s32 row;
  ConstructResourceHandle(&editor->vtable30548);
  ConstructSceneBase(editor, &target_02207d8c);
  *((M2C_UNK **) &editor->vtable) = &target_02207f6c;
  *((M2C_UNK **) &editor->vtable30548) = &target_0220803c;
  *((M2C_UNK **) &editor->vtable38) = &target_02207fcc;
  ConstructSceneControlBase(&editor->images[0]);
  ConstructSceneControlBase(&editor->images[1]);
  ConstructSceneControlBase(&editor->images[2]);
  ConstructSceneControlBase(&editor->images[3]);
  ConstructSceneControlBase(&editor->images[4]);
  ConstructSceneControlBase(&editor->images[5]);
  ConstructSceneControlBase(&editor->images[6]);
  ConstructSceneControlBase(&editor->images[7]);
  ConstructSceneControlBase(&editor->images[8]);
  ConstructSceneControlBase(&editor->images[9]);
  ConstructSceneControlBase(&editor->images[10]);
  ConstructSceneControlBase(&editor->images[11]);
  ConstructSceneControlBase(&editor->images[12]);
  InitCallbackWidget(&editor->toolGroup);
  ConstructArrayElements(editor->toolButtons, 4, BUTTON_SIZE, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(&editor->group2CA4);
  ConstructArrayElements(editor->buttons2D8C, 2, BUTTON_SIZE, ConstructDerivedObject, DestructWidget_020129c0);
  ConstructMenuControlBaseB(&editor->list3074);
  ConstructArrayElements(editor->widgets314C, 13, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list43FC);
  ConstructArrayElements(editor->widgets44D4, 4, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->panelList);
  ConstructArrayElements(editor->panelWidgets, 5, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list529C);
  ConstructArrayElements(editor->widgets5374, 7, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list5D84);
  ConstructArrayElements(editor->widgets5E5C, 2, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->overviewList);
  ConstructArrayElements(editor->overview, 54, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->noteSpriteList);
  ConstructArrayElements(editor->noteSprites, 4 * MUSIC_STEPS, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->beatList);
  ConstructArrayElements(editor->beatWidgets, MUSIC_BEATS, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list174E4);
  ConstructArrayElements(editor->widgets175BC, 32, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list1A3BC);
  ConstructArrayElements(editor->widgets1A494, 2, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list1A774);
  ConstructArrayElements(editor->widgets1A84C, 2, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->list1AB2C);
  ConstructArrayElements(editor->widgets1AC04, 10, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->drumIconList);
  ConstructArrayElements(editor->drumIcons, MUSIC_DRUM_IDS, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->keyList);
  ConstructArrayElements(editor->keys, MUSIC_NOTE_SLOTS, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->flyingNotesList);
  ConstructArrayElements(editor->flyingNotes, 10, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->volumePickerList);
  ConstructArrayElements(editor->volumePicker, 8, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&editor->panPickerList);
  ConstructArrayElements(editor->panPicker, 8, WIDGET_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructWidget_0200dcd0(editor->listControl21C0C);
  ConstructWidget_0200dcd0(editor->listControl21CD4);
  ConstructWidgetList_02011758(&editor->noteLabel);
  ConstructWidgetList_02011758(&editor->widget21F0C);
  ConstructWidgetList_02011758(&editor->widget2207C);
  ConstructArrayElements(editor->particles, 6, 0x18C, ConstructSpriteObject, DestructWidget_02012968);
  ConstructListControl(editor->listControl22B34);
  ConstructSceneTextWidget(editor->sceneObject);
  ConstructWidgetList_02011758(&editor->widget23000);
  InitPromptSprite(editor->textPanel);
  InitSoundHandle(&editor->soundEffects);
  InitSoundHandle(&editor->sound23484);
  ConstructArrayElements(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, InitSoundHandle, DestroySoundHandle);
  InitSoundHandle(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
  ConstructSoundMenuControl_021de6f0(&editor->picker);
  ConstructTempoTiming(&editor->timing);
  InitWidgetArray(editor->object2BE6C);
  ConstructMenuWidget(editor->imageBuffer);
  InitAudioStreamFields(editor->audioStream);
  ConstructWaveChannel(editor->micInput);
  InitializeSongGenerator(&editor->generator);
  step = 0;
  editor->paletteHandle = 0;
  editor->textureHandle = 0;
  editor->paletteFile = 0;
  editor->textureFile = 0;
  editor->handles24D8[0] = 0;
  editor->handles24D8[1] = 0;
  editor->values24E0[0] = 0;
  editor->values24E0[1] = 0;
  editor->playState = 0;
  editor->selectState = 0;
  editor->savedTool = 0;
  editor->firstVisibleStep = 0;
  editor->value2B750 = 0;
  editor->drawStep = -1;
  editor->drawSprite = 0;
  editor->lastTouchedNote = -1;
  editor->undoAvailable = 0;
  editor->undone = 0;
  editor->editPending = 0;
  editor->blinkTime = 0;
  editor->blendLevel = 0;
  editor->blendStep = 0;
  editor->pickerValue = 0;
  editor->eraseBackedUp = 0;
  editor->gridTouched = 0;
  editor->trackListShift = 0;
  editor->flag2B778 = 0;
  editor->flag2B779 = 0;
  do
  {
    editor->clipNotes[step] = MUSIC_NO_NOTE;
    for (row = 0; row < MUSIC_DRUM_ROWS; row++)
    {
      editor->clipDrums[row][step] = MUSIC_NO_NOTE;
    }
    step += 1;
  }
  while (step < 16);
  editor->settingsOpen = 0;
  editor->touchX = 0;
  editor->touchY = 0;
  editor->selectLeft = 0;
  editor->selectTop = 0;
  editor->selectRight = 0;
  editor->selectBottom = 0;
  editor->moveX = 0;
  editor->moveY = 0;
  editor->selectTrack = -1;
  editor->selectFirstStep = 0;
  editor->selectEndStep = 0;
  editor->value2CFB0 = -1;
  editor->list174E4Visible = 0;
  SetFields70And74(&gKeyInput, 0xC, 1);
  return editor;
}
