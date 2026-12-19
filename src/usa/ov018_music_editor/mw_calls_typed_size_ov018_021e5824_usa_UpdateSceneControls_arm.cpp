/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNoteEditorResumeButton ov018_021e5824_usa_UpdateSceneControls
#define gLid target_021a2b3c
#define gSound target_020ca010
#define gNoteEditorCallbacks target_02207820
#define SetMasterVolume target_0200620c
#define SetControlVisibility target_0200ea20
#define StartMicInputSampling target_020183a4
#define ShowTimedButtonHint target_02037cf8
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
void StartMicInputSampling(u8 *);
void ShowTimedButtonHint(NoteEditor *, MusicWidget *, int, int);
}

#define COUNT_IN_STEPS (-20)

/* Probably the resume button of the note editor (the counterpart of
 * UpdateSceneControls_021e5714): sets playState back to 1, gives the
 * button table entry 102 as its callback6C, sets imageF4 of
 * widgets1A84C[1], widgets1AC04[0] and overview[2] to 1, shows
 * widgets1AC04[0], clears
 * bit 2 of overview[2].motionFlags and, with the microphone tool,
 * starts the sound stream and lowers the master volume to 50. The
 * prompt animation depends on whether the timing is still at the
 * count-in. */
extern "C" void HandleNoteEditorResumeButton(NoteEditor *editor,
                                             MusicWidget *button) {
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)button, 0, 1, 0);
  ShowTimedButtonHint(editor, button, (editor->timing.step == COUNT_IN_STEPS ? 0 : 2), 0);
  {
    MemberCallbackRecord callback = gNoteEditorCallbacks[102];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&button->callback6C = callback;
  }
  editor->playState = 1;
  editor->widgets1A84C[1].imageF4 = 1;
  editor->widgets1AC04[0].imageF4 = 1;
  SetControlVisibility(&editor->widgets1AC04[0], 1);
  editor->overview[2].motionFlags = (editor->overview[2].motionFlags & ~4);
  editor->overview[2].imageF4 = 1;
  if (editor->toolGroup.selected == NOTE_TOOL_MICROPHONE) {
    StartMicInputSampling(editor->micInput);
    SetMasterVolume(gSound, 50, 1);
    gLid[0x5] = (gLid[0x5] | 32);
  }
  editor->picker.demoPlaying = (editor->playState != 1 ? 1 : 0);
}
