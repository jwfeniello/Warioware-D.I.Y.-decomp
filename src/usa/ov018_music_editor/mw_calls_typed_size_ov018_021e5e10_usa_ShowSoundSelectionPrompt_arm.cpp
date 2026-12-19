/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenPanPickerPrompt ov018_021e5e10_usa_ShowSoundSelectionPrompt
#define gNoCallback target_020bfc00
#define gNoteEditorCallbacks target_02207820
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define IsEditedPatternLocked target_021ec084
#define gMessageBank target_021a2760
#define gMusicEditSong target_021a2c50
#define OpenPanPickerPrompt_data_0220859a target_0220859a
#define OpenPanPickerPrompt_data_0220859c target_0220859c
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define ShowButtonHint target_02037c78
#define SetPromptLayout target_02038880
#define ShowPromptPair target_0203812c
#define LoadUpperScoreBackground target_021ea640
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define PlaceDisplayObject target_0200ef44
#define InvokeWidgetCallback target_0200e814
/* NAMES END */

#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback, gNoteEditorCallbacks[];
extern u8 gMessageBank[];
extern u8 *gMusicEditSong; /* a MusicSong; declaring it as one changes the code */
extern int gMusicEditPatternIndex, gMusicEditTrack;
/* x and y of the pan option widgets in a 64-byte-per-widget layout
 * table. */
extern short OpenPanPickerPrompt_data_0220859a[], OpenPanPickerPrompt_data_0220859c[];
int IsEditedPatternLocked(NoteEditor *), GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(NoteEditor *, MusicWidget *, int, int, int), SetMusicSettingSpriteFrame10C(NoteEditor *, int),
    ShowButtonHint(NoteEditor *, MusicWidget *, int),
    SetPromptLayout(NoteEditor *, int, int, int, int, int, int, int, int, MusicImage *, int,
                    int, int, int, int, int, int),
    ShowPromptPair(NoteEditor *, MusicWidgetList *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    LoadUpperScoreBackground(NoteEditor *), SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int),
    PlaceDisplayObject(MusicWidget *, short, short);
void InvokeWidgetCallback(MusicWidget *);
}

/* patterns[gMusicEditPatternIndex].pan[gMusicEditTrack], as an unsigned byte. */
#define EDIT_TRACK_PAN (gMusicEditSong + gMusicEditPatternIndex * MUSIC_PATTERN_SIZE + gMusicEditTrack) \
    [MUSIC_SONG_PATTERNS_OFFSET + MUSIC_PATTERN_PAN_OFFSET]
#define LAYOUT_SHORTS 32 /* 64 bytes per widget in the layout table */

/* Opens the pan picker for the edited track, unless the pattern is locked
 * (IsEditedPatternLocked). pickerValue starts at the track's pan index 0-4;
 * its option widget (panPicker[2 + index]) gets the text highlight, the
 * cursor panPicker[7] moves to that option's position from the layout
 * table, and panPicker[1] takes the option's x and runs its callback.
 * Prompt text is message 0x120007 in frame images[1], with handlers 89 and
 * 87. */
extern "C" void OpenPanPickerPrompt(NoteEditor *editor,
                                                  MusicWidget *button) {
  if (IsEditedPatternLocked(editor))
    return;
  *(MemberCallbackRecord *)&editor->callback94 = gNoCallback;
  ShowButtonStateAndPlaySound(editor, button, 0, 0, 0);
  SetMusicSettingSpriteFrame10C(editor, 1);
  int option = EDIT_TRACK_PAN + 2;
  ShowButtonHint(editor, &editor->panPicker[option], 0);
  editor->pickerValue = EDIT_TRACK_PAN;
  SetPromptLayout(editor, 6, 4, 20, 16, 8, 6, 16, 2, &editor->images[1],
                  GetMessageString(gMessageBank, 0x120007), 768, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p1, p0;
  p0 = gNoteEditorCallbacks[87];
  p0.encodedThisAdjustment -= 112;
  p1 = gNoteEditorCallbacks[89];
  p1.encodedThisAdjustment -= 112;
  ShowPromptPair(editor, &editor->panPickerList, p1, p0, gNoCallback,
                  gNoCallback);
  LoadUpperScoreBackground(editor);
  SetSoundEditorPanelFlags_021e6f48(editor, 1);
  editor->list43FC.flags &= ~128;
  PlaceDisplayObject(&editor->panPicker[7], OpenPanPickerPrompt_data_0220859a[option * LAYOUT_SHORTS],
                  OpenPanPickerPrompt_data_0220859c[option * LAYOUT_SHORTS]);
  editor->panPicker[1].x = editor->panPicker[option].x;
  InvokeWidgetCallback(&editor->panPicker[1]);
}
