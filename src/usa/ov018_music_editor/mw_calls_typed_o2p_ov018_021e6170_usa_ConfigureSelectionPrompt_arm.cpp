/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSelectionPrompt_021e6170 ov018_021e6170_usa_ConfigureSelectionPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
#define gNoteEditorCallbacks target_02207820
#define ShowButtonStateAndPlaySound target_02037bd4
#define LoadUpperScoreBackground target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(NoteEditor *, MusicImage *, int, int, int, int, int, int),
    ShowPromptChoice2(NoteEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
extern MemberCallbackRecord gNoteEditorCallbacks[];
void ShowButtonStateAndPlaySound(NoteEditor *, MusicWidget *, int, int, int), LoadUpperScoreBackground(NoteEditor *),
    SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int), SetControlVisibility(MusicWidget *, int);
}
/* Table entry `index` as a handler of the base class at 0x38. */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = gNoteEditorCallbacks[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Button handler: clears callback94 and opens a prompt (message 0x120000)
 * in frame images[1] with handlers 85 and 39, draws its window frame
 * unless the microphone tool is selected, and hides the panel controls
 * and widgets44D4[3]. */
extern "C" void ConfigureSelectionPrompt_021e6170(NoteEditor *editor,
                                                  MusicWidget *button) {
  *(MemberCallbackRecord *)&editor->callback94 = gNoCallback;
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  SizePromptToText(editor, &editor->images[1],
                  GetMessageString(gMessageBank, 0x120000), 768, 1, 11, 12,
                  20);
  ShowPromptChoice2(editor, 0, panelCallback(85), panelCallback(39),
                  gNoCallback, gNoCallback, gNoCallback);
  if (editor->toolGroup.selected != NOTE_TOOL_MICROPHONE)
    LoadUpperScoreBackground(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  SetControlVisibility(&editor->widgets44D4[3], 0);
}
