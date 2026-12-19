/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNoteEditorPlayButton ov018_021e54a0_usa_SelectInstrumentPlaybackTab
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gLid target_021a2b3c
#define SetEntryAnimation target_02011960
#define SaveUndoPattern target_021e973c
#define gNoteEditorCallbacks target_02207820
#define gMusicEditOption target_021a2c40
#define gMusicEditTempo target_020c0b60
#define gBgLayers target_021a0ad0
#define gSound target_020ca010
#define _s32_div_f target_020b3f68
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowTimedButtonHint target_02037cf8
#define InitTempoTiming target_020346e8
#define CopyTilemapRectangle target_0200906c
#define UpdatePlayheadSprites target_021eb160
#define SetMasterVolume target_0200620c
#define MarkNoteEditorEdited target_021e9834
#define StartMicInputSampling target_020183a4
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
extern Binding gNoCallback; /* empty callback */
extern int gMusicEditOption;
extern int gMusicEditTempo; /* tempo index, or -1 for 120 BPM */
extern u8 gBgLayers[], gSound[], gLid[];
int _s32_div_f(int, int);
void ShowButtonStateAndPlaySound(NoteEditor *, MusicWidget *, int, int, int),
    ShowTimedButtonHint(NoteEditor *, MusicWidget *, int, int), SetEntryAnimation(void *, int, int),
    InitTempoTiming(MusicTiming *, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, MusicImage *, int, int),
    SetControlVisibility(void *, int), UpdatePlayheadSprites(NoteEditor *),
    SetMasterVolume(u8 *, int, int),
    SaveUndoPattern(NoteEditor *), MarkNoteEditorEdited(NoteEditor *), StartMicInputSampling(u8 *);
}

#define COUNT_IN_STEPS (-20) /* timing starts this far before step 0 with the microphone tool */

/* Play button of the note editor (probably): sets playState to 1 and
 * gives the button table entry 106 as its callback6C. With the microphone
 * tool it first saves the pattern (SaveUndoPattern), shows the
 * controls list1A774, widgets1A84C and widgets1AC04[0], sets
 * widgets1A84C[1].imageFC to the tempo as a ratio of 120 BPM (20.12 fixed
 * point), redraws images[11], hides list1A3BC and clears the button's
 * callback5C and the scene's callback94. Sets the overview playhead (overview[2]) to
 * its playing frame and shows widgets5E5C[0] and overview[49]. With
 * the microphone tool the timing starts with the count-in, the sound
 * stream starts and the master volume drops to 50. The picker's demo
 * phrase stays enabled only while playState is not 1. */
extern "C" void HandleNoteEditorPlayButton(NoteEditor *editor, MusicWidget *button) {
  s32 tempo;
  s32 frame;
  s8 demoPlaying;

  ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
  ShowTimedButtonHint(editor, button, 0, 0);
  *(Binding *)&button->callback6C = static_cast<Binding>(gNoteEditorCallbacks[106]);
  editor->playState = 1;
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    SaveUndoPattern(editor);
    MarkNoteEditorEdited(editor);
    SetControlVisibility(&editor->list1A774, 1);
    SetControlVisibility(&editor->widgets1A84C[0], 1);
    SetEntryAnimation(&editor->widgets1A84C[1], 0, 0);
    editor->widgets1A84C[1].imageF4 = 1;
    SetControlVisibility(&editor->widgets1AC04[0], 1);
    tempo = gMusicEditTempo;
    if (tempo == -1) {
      tempo = MUSIC_TEMPO_DEFAULT;
    }
    editor->widgets1A84C[1].imageFC =
        _s32_div_f(MUSIC_TEMPO_BPM(tempo) << 0xC, 120);
    CopyTilemapRectangle(gBgLayers, 3, 1, 0x18U, 0x13U, &editor->images[11], 3, 1);
    SetControlVisibility(&editor->list1A3BC, 0);
    *(Binding *)&button->callback5C = gNoCallback;
    *(Binding *)&editor->callback94 = gNoCallback;
  }
  editor->overview[2].motionFlags = (u8)(editor->overview[2].motionFlags & ~4);
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    frame = 6;
  } else if (gMusicEditOption == 1) {
    frame = 3;
  } else {
    frame = 0;
  }
  SetEntryAnimation(&editor->overview[2], 0, frame + 1);
  SetControlVisibility(&editor->widgets5E5C[0], 1);
  SetControlVisibility(&editor->overview[49], 1);
  UpdatePlayheadSprites(editor);
  editor->overview[2].imageFC = 0x2000;
  editor->overview[3].imageFC = 0x2000;
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    InitTempoTiming(&editor->timing, COUNT_IN_STEPS);
    StartMicInputSampling(editor->micInput);
    SetMasterVolume(gSound, 0x32, 1);
    gLid[5] = (u8)(gLid[5] | 0x20);
  }
  if (editor->playState != 1) {
    demoPlaying = 1;
  } else {
    demoPlaying = 0;
  }
  editor->picker.demoPlaying = demoPlaying;
}
