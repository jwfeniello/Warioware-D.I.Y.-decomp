/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNoteEditorPauseButton ov018_021e5714_usa_UpdateSceneControls
#define gLid target_021a2b3c
#define gSound target_020ca010
#define gNoteEditorCallbacks target_02207820
#define SetMasterVolume target_0200620c
#define SetControlVisibility target_0200ea20
#define StopMicInputSampling target_020183dc
#define ShowTimedButtonHint target_02037cf8
#define UpdatePlayheadSprites target_021eb160
#define StopNoteEditorVoices target_021ebda8
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gSound[];
extern u8 gLid[];
extern MemberCallbackRecord gNoteEditorCallbacks[];
void SetMasterVolume(u8 *, int, int);
void SetControlVisibility(void *, int);
void StopMicInputSampling(u8 *);
void ShowTimedButtonHint(NoteEditor *, MusicWidget *, int, int);
void UpdatePlayheadSprites(NoteEditor *);
void StopNoteEditorVoices(NoteEditor *);
}

/* Probably the pause button of the note editor: sets playState to 2,
 * gives the button table entry 42 as its callback6C, clears imageF4 of
 * widgets1A84C[1] and overview[2], hides widgets1AC04[0], marks the overview playhead (bit 2 of
 * overview[2].motionFlags), mutes the tracks and, with the microphone
 * tool, stops the sound stream and restores the master volume. The
 * picker's demo phrase is enabled again. */
extern "C" void HandleNoteEditorPauseButton(NoteEditor *editor,
                                             MusicWidget *button) {
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)button, 1, 1, 2);
  ShowTimedButtonHint(editor, button, 1, 0);
  {
    MemberCallbackRecord callback = gNoteEditorCallbacks[42];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&button->callback6C = callback;
  }
  editor->playState = 2;
  editor->widgets1A84C[1].imageF4 = 0;
  SetControlVisibility(&editor->widgets1AC04[0], 0);
  editor->overview[2].motionFlags = (editor->overview[2].motionFlags | 4);
  editor->overview[2].imageF4 = 0;
  UpdatePlayheadSprites(editor);
  StopNoteEditorVoices(editor);
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    StopMicInputSampling(editor->micInput);
    SetMasterVolume(gSound, 127, 1);
    gLid[0x5] = (gLid[0x5] & ~32);
  }
  editor->picker.demoPlaying = (editor->playState != 1 ? 1 : 0);
}
