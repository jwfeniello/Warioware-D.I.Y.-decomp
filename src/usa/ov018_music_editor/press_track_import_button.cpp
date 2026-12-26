
#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov018_music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback;
void SizePromptToText(NoteEditor *, MusicImage *, int, int, int, int, int, int),
    ShowPromptChoice2(NoteEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
extern MemberCallbackRecord gNoteEditorCallbacks[];
void LoadUpperScoreBackground(NoteEditor *);
}
/* Table entry `index` as a handler of the base class at 0x38. */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = gNoteEditorCallbacks[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

/* Button handler: clears callback94 and opens a prompt (message 0x120000,
 * "Delete note markers in this track and import a track from another phrase?")
 * in frame images[1] with handlers 85 and 39, draws its window frame
 * unless the microphone tool is selected, and hides the panel controls
 * and widgets44D4[3]. */
extern "C" void PressTrackImportButton(NoteEditor *editor,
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
  SetSoundEditorPanelFlags(editor, 1);
  SetControlVisibility(&editor->widgets44D4[3], 0);
}
