/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PreviewTrackInstrument ov018_021e7094_usa_PreviewTrackInstrument
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SaveUndoPattern target_021e973c
#define gMessageBank target_021a2760
#define ConfigureScoreWindow target_021ea214
#define ShowBarTextThenDefault target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define MarkNoteEditorEdited target_021e9834
#define GetMessageString target_0200c3cc
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreWindow(NoteEditor *), SetMusicSettingSpriteFrame107(NoteEditor *, int),
    SetMusicSettingSpriteFrame10C(NoteEditor *, int), ShowBarTextThenDefault(NoteEditor *, int),
    SetSoundEditorPanelFlags_021e6f48(NoteEditor *, int), SaveUndoPattern(NoteEditor *), MarkNoteEditorEdited(NoteEditor *);
int GetMessageString(u8 *, int);
}
extern "C" {
void CopySoundTrackIcon(MusicInstrumentPicker *, MusicWidget *), UploadDrumPreviewTiles(MusicInstrumentPicker *);
}

/* Sets up the prompt for choosing the edited track's instrument (message
 * 0x130042, or 0x130043 for the rhythm track), then previews the choice:
 * if the selection (pickerValue) differs from the pattern's instrument,
 * it is stored, SaveUndoPattern runs, and the old instrument is
 * put back. */
extern "C" void PreviewTrackInstrument(NoteEditor *editor) {
  ConfigureScoreWindow(editor);
  CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
  if (gMusicEditTrack == MUSIC_RHYTHM_TRACK)
    UploadDrumPreviewTiles(&editor->picker);
  ShowBarTextThenDefault(
      editor, GetMessageString(gMessageBank, 0x130042 + (gMusicEditTrack == MUSIC_RHYTHM_TRACK)));
  SetSoundEditorPanelFlags_021e6f48(editor, 0);
  /* `value` holds the pattern index, then the old instrument; one variable
   * for both keeps the retail register use. */
  long value = (long)gMusicEditPatternIndex;
  int selected = editor->pickerValue;
  u8 *pattern = (u8 *)&gMusicEditSong->patterns[(int)value];
  /* pattern->instrument[track]; the byte offsets and the volatile read keep
   * the retail address arithmetic. */
  if (selected == *(volatile u8 *)((pattern + gMusicEditTrack) + MUSIC_PATTERN_INSTRUMENT_OFFSET))
    return;
  value = (long)(pattern + MUSIC_PATTERN_INSTRUMENT_OFFSET)[gMusicEditTrack];
  (pattern + MUSIC_PATTERN_INSTRUMENT_OFFSET)[gMusicEditTrack] = selected;
  SaveUndoPattern(editor);
  ((u8 *)gMusicEditSong->patterns[gMusicEditPatternIndex].instrument)[gMusicEditTrack] = (u8)value;
  MarkNoteEditorEdited(editor);
}
