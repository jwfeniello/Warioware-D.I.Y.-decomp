/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundEditorScene_021e039c ov018_021e039c_usa_guided
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayContainerB target_0200feb4
#define DestructSprite target_02012898
#define ConstructTilemap target_02008c18
#define ConstructSoundPlayer target_02005b54
#define SetKeyRepeat target_02004f40
#define ConstructDisplayObjectB target_0200dcd0
#define ConstructDisplayButton target_02011b58
#define ConstructRadioButtonContainer target_02011bc0
#define DestructDisplayButton target_020129c0
#define gKeyInput target_020c975c
#define ConstructTask target_0200138c
#define DestructSoundPlayer target_02005b70
#define ConstructSpriteEx2 target_020119c8
#define ConstructDisplayFade target_02011f90
#define DestructSpriteEx2 target_02012968
#define ConstructBitmapData target_02012a90
#define InitTileLayer target_0201683c
#define InitHelpText target_02016fac
#define ConstructMicInput target_020184f8
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define InitializeSongGenerator target_021f7b48
#define gNoteEditorVtable target_02207f6c
#define vtable_CGTSEditor target_02207fcc
#define vtable_CGTSEditor_0220803c target_0220803c
#define ConstructSoundMenuControl_021de6f0 target_021de6f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

s32 ConstructTask();
s32 SetKeyRepeat();
s32 ConstructSoundPlayer();
s32 DestructSoundPlayer();
s32 ConstructTilemap();
s32 ConstructDisplayObjectB();
s32 ConstructDisplayContainerB();
s32 ConstructSpriteB();
s32 ConstructSpriteEx2();
s32 ConstructDisplayButton();
s32 ConstructRadioButtonContainer();
s32 ConstructDisplayFade();
s32 DestructSprite();
s32 DestructSpriteEx2();
s32 DestructDisplayButton();
s32 ConstructBitmapData();
s32 InitTileLayer();
s32 InitHelpText();
s32 ConstructMicInput();
s32 ConstructTempoTiming();
s32 ConstructSceneBase();
s32 ConstructMask();
s32 ConstructEventProc();
s32 InitializeSongGenerator();
extern u8 gKeyInput[];
extern u8 target_02207d8c[];
extern u8 gNoteEditorVtable[]; /* vtable at 0 */
extern u8 vtable_CGTSEditor[]; /* vtable at 0x38 */
extern u8 vtable_CGTSEditor_0220803c[]; /* vtable at 0x30548 */
extern s32 ConstructSoundMenuControl_021de6f0();
typedef s32 Function();
void ConstructArrayElements(void *, unsigned, unsigned, Function *, Function *);

#define WIDGET_SIZE 0x170
#define BUTTON_SIZE 0x174

/* Constructor of the note editor scene: builds every member in layout
 * order (the reverse of DestructSoundEditorScene), sets the three vtables,
 * then clears the handles and the editing state; drawStep,
 * lastTouchedNote and selectTrack start at -1 and the clipboard is empty.
 * Ends with SetKeyRepeat(gKeyInput, 12, 1). */
NoteEditor *ConstructSoundEditorScene_021e039c(NoteEditor *editor)
{
  s32 step;
  s32 row;
  ConstructTask(&editor->vtable30548);
  ConstructSceneBase(editor, target_02207d8c);
  *((void **) &editor->vtable) = gNoteEditorVtable;
  *((void **) &editor->vtable30548) = vtable_CGTSEditor_0220803c;
  *((void **) &editor->vtable38) = vtable_CGTSEditor;
  ConstructTilemap(&editor->images[0]);
  ConstructTilemap(&editor->images[1]);
  ConstructTilemap(&editor->images[2]);
  ConstructTilemap(&editor->images[3]);
  ConstructTilemap(&editor->images[4]);
  ConstructTilemap(&editor->images[5]);
  ConstructTilemap(&editor->images[6]);
  ConstructTilemap(&editor->images[7]);
  ConstructTilemap(&editor->images[8]);
  ConstructTilemap(&editor->images[9]);
  ConstructTilemap(&editor->images[10]);
  ConstructTilemap(&editor->images[11]);
  ConstructTilemap(&editor->images[12]);
  ConstructRadioButtonContainer(&editor->toolGroup);
  ConstructArrayElements(editor->toolButtons, 4, BUTTON_SIZE, ConstructDisplayButton, DestructDisplayButton);
  ConstructRadioButtonContainer(&editor->group2CA4);
  ConstructArrayElements(editor->buttons2D8C, 2, BUTTON_SIZE, ConstructDisplayButton, DestructDisplayButton);
  ConstructDisplayContainerB(&editor->list3074);
  ConstructArrayElements(editor->widgets314C, 13, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list43FC);
  ConstructArrayElements(editor->widgets44D4, 4, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->panelList);
  ConstructArrayElements(editor->panelWidgets, 5, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list529C);
  ConstructArrayElements(editor->widgets5374, 7, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list5D84);
  ConstructArrayElements(editor->widgets5E5C, 2, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->overviewList);
  ConstructArrayElements(editor->overview, 54, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->noteSpriteList);
  ConstructArrayElements(editor->noteSprites, 4 * MUSIC_STEPS, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->beatList);
  ConstructArrayElements(editor->beatWidgets, MUSIC_BEATS, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list174E4);
  ConstructArrayElements(editor->widgets175BC, 32, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list1A3BC);
  ConstructArrayElements(editor->widgets1A494, 2, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list1A774);
  ConstructArrayElements(editor->widgets1A84C, 2, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->list1AB2C);
  ConstructArrayElements(editor->widgets1AC04, 10, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->drumIconList);
  ConstructArrayElements(editor->drumIcons, MUSIC_DRUM_IDS, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->keyList);
  ConstructArrayElements(editor->keys, MUSIC_NOTE_SLOTS, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->flyingNotesList);
  ConstructArrayElements(editor->flyingNotes, 10, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->volumePickerList);
  ConstructArrayElements(editor->volumePicker, 8, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&editor->panPickerList);
  ConstructArrayElements(editor->panPicker, 8, WIDGET_SIZE, ConstructSpriteB, DestructSprite);
  ConstructDisplayObjectB(editor->listControl21C0C);
  ConstructDisplayObjectB(editor->listControl21CD4);
  ConstructSpriteB(&editor->noteLabel);
  ConstructSpriteB(&editor->widget21F0C);
  ConstructSpriteB(&editor->widget2207C);
  ConstructArrayElements(editor->particles, 6, 0x18C, ConstructSpriteEx2, DestructSpriteEx2);
  ConstructDisplayFade(editor->listControl22B34);
  ConstructMask(editor->sceneObject);
  ConstructSpriteB(&editor->widget23000);
  ConstructEventProc(editor->textPanel);
  ConstructSoundPlayer(&editor->soundEffects);
  ConstructSoundPlayer(&editor->sound23484);
  ConstructArrayElements(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, ConstructSoundPlayer, DestructSoundPlayer);
  ConstructSoundPlayer(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
  ConstructSoundMenuControl_021de6f0(&editor->picker);
  ConstructTempoTiming(&editor->timing);
  InitTileLayer(editor->object2BE6C);
  ConstructBitmapData(editor->imageBuffer);
  InitHelpText(editor->audioStream);
  ConstructMicInput(editor->micInput);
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
  SetKeyRepeat(gKeyInput, 0xC, 1);
  return editor;
}
