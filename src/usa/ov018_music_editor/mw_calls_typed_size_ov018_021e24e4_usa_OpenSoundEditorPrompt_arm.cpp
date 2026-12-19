/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundEditorPrompt ov018_021e24e4_usa_OpenSoundEditorPrompt
#define InitNoteEditorScene target_021e2770
#define gMessageBank target_021a2760
#define gNoteEditorCallbacks target_02207820
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MarkNoteEditorEdited target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[];
extern int target_021a2be4; /* pattern to copy a track from, or -1 */
extern MemberCallbackRecord gNoteEditorCallbacks[], gNoCallback;
void InitNoteEditorScene(NoteEditor *),
    SizePromptToText(NoteEditor *, MusicImage *, int, int, int, int, int, int),
    ShowPromptSingleA(NoteEditor *, MemberCallbackRecord, MemberCallbackRecord),
    SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int), SetControlVisibility(MusicWidget *, int),
    PlaySoundEffect(MusicSound *, int), MarkNoteEditorEdited(NoteEditor *);
int GetMessageString(u8 *, int);
}

/* Calls InitNoteEditorScene, then, if a pattern to copy a track from is set
 * (target_021a2be4 >= 0), opens a prompt (message 0x120001) in the frame
 * images[1] with table entry 78 as its handler, hides the panel controls
 * and widgets44D4[3], and plays sound effect 35 and the open sound. */
extern "C" void OpenSoundEditorPrompt(NoteEditor *editor) {
  InitNoteEditorScene(editor);
  if (target_021a2be4 >= 0) {
    SizePromptToText(editor, &editor->images[1], GetMessageString(gMessageBank, 0x120001),
                    0x300, 1, 11, 12, 20);
    MemberCallbackRecord cb = gNoteEditorCallbacks[78];
    cb.encodedThisAdjustment -= 112;
    ShowPromptSingleA(editor, cb, gNoCallback);
    SetSoundEditorPanelFlags_021e6f48(editor, 1);
    SetControlVisibility(&editor->widgets44D4[3], 0);
    PlaySoundEffect(&editor->soundEffects, 35);
    MarkNoteEditorEdited(editor);
  }
}
