/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNoteEditorStopButton ov018_021e5240_usa_SelectInstrumentEditingTab
#define SetControlVisibility target_0200ea20
#define gLid target_021a2b3c
#define SetEntryAnimation target_02011960
#define gNoteEditorCallbacks target_02207820
#define gMusicEditOption target_021a2c40
#define gBgLayers target_021a0ad0
#define gSound target_020ca010
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowTimedButtonHint target_02037cf8
#define InitTempoTiming target_020346e8
#define CopyTilemapRectangle target_0200906c
#define UpdatePlayheadSprites target_021eb160
#define StopNoteEditorVoices target_021ebda8
#define StopMicInputSampling target_020183dc
#define SetMasterVolume target_0200620c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"
/* The note editor as C++ sees it: 0x38 bytes, then the base class whose
 * vtable is vtable38. Handlers in the table at 02207820 are member
 * functions of the scene; static_cast to the base's member pointer type
 * gives the 8-byte callback that widgets store. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action gNoteEditorCallbacks[];
extern int gMusicEditOption;
extern u8 gBgLayers[], gSound[], gLid[];
void ShowButtonStateAndPlaySound(NoteEditor *, MusicWidget *, int, int, int),
    ShowTimedButtonHint(NoteEditor *, MusicWidget *, int, int), SetEntryAnimation(void *, int, int),
    InitTempoTiming(MusicTiming *, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, MusicImage *, int, int),
    SetControlVisibility(void *, int), UpdatePlayheadSprites(NoteEditor *), StopNoteEditorVoices(NoteEditor *),
    StopMicInputSampling(u8 *), SetMasterVolume(u8 *, int, int);
}

#define COUNT_IN_STEPS (-20) /* timing starts this far before step 0 with the microphone tool */

/* Stop button of the note editor (probably): sets playState to 0 and
 * resets the timing (with the microphone tool, to the count-in), enables
 * the first three tool buttons; with the microphone tool, redraws
 * images[11] and shows list1A3BC instead of list1A774 and list1AB2C. Sets
 * the overview playhead (overview[2]) to its stopped frame, hides
 * widgets5E5C[0], overview[49] and [44]-[48], mutes the tracks, stops
 * the sound stream and restores the master volume; the picker's demo
 * phrase is enabled again. */
extern "C" void HandleNoteEditorStopButton(NoteEditor *editor, MusicWidget *widget) {
  s32 tempo;
  s32 useMic;
  s32 frame;
  s32 index;
  s8 demoPlaying;

  ShowButtonStateAndPlaySound(editor, widget, 0U, 1, 0);
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    useMic = 1;
  } else {
    useMic = 0;
  }
  ShowTimedButtonHint(editor, widget, useMic, 0);
  SetEntryAnimation(&editor->widgets44D4[1], 2, 0);
  *(Binding *)&editor->widgets44D4[1].callback6C = static_cast<Binding>(gNoteEditorCallbacks[109]);
  tempo = 0;
  editor->playState = 0;
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    tempo = COUNT_IN_STEPS;
  }
  InitTempoTiming(&editor->timing, tempo);
  editor->toolButtons[0].widget.motionFlags = (u8)((editor->toolButtons[0].widget.motionFlags & ~1) | 1);
  editor->toolButtons[1].widget.motionFlags = (u8)((editor->toolButtons[1].widget.motionFlags & ~1) | 1);
  editor->toolButtons[2].widget.motionFlags = (u8)((editor->toolButtons[2].widget.motionFlags & ~1) | 1);
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    CopyTilemapRectangle(gBgLayers, 3, 1, 0x18U, 0x13U, &editor->images[11], 3, 1);
    SetControlVisibility(&editor->list1A3BC, 1);
    SetControlVisibility(&editor->list1A774, 0);
    SetControlVisibility(&editor->list1AB2C, 0);
  }
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    frame = 6;
  } else if (gMusicEditOption == 1) {
    frame = 3;
  } else {
    frame = 0;
  }
  SetEntryAnimation(&editor->overview[2], 0, frame);
  editor->overview[2].motionFlags = (u8)(editor->overview[2].motionFlags | 4);
  SetControlVisibility(&editor->widgets5E5C[0], 0);
  SetControlVisibility(&editor->overview[49], 0);
  UpdatePlayheadSprites(editor);
  index = 0;
  editor->overview[2].imageFC = 0x1000;
  do {
    SetControlVisibility(&editor->overview[index + 44], 0);
    index += 1;
  } while (index < 5);
  StopNoteEditorVoices(editor);
  StopMicInputSampling(editor->micInput);
  SetMasterVolume(gSound, 0x7F, 1);
  gLid[5] = (u8)(gLid[5] & ~0x20);
  if (editor->playState != 1) {
    demoPlaying = 1;
  } else {
    demoPlaying = 0;
  }
  editor->picker.demoPlaying = demoPlaying;
}
