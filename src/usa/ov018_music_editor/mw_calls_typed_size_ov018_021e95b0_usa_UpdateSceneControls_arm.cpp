/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNoteEditorUndoButton ov018_021e95b0_usa_UpdateSceneControls
#define ShowTimedButtonHint target_02037cf8
#define gNoteEditorCallbacks target_02207820
#define PlaySoundEffect target_02005ba4
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define RestoreUndoPattern target_021e977c
#define SaveRedoPattern target_021e97b8
#define RestoreRedoPattern target_021e97f8
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshPatternOverview target_021eac94
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicCallback gNoteEditorCallbacks[]; /* the note editor's callback table */
void PlaySoundEffect(MusicSound *, int);
void ShowTimedButtonHint(NoteEditor *, MusicWidget *, int, int);
void CopySoundTrackIcon(MusicInstrumentPicker *, MusicWidget *);
void UploadDrumPreviewTiles(MusicInstrumentPicker *);
void RestoreUndoPattern(NoteEditor *);
void SaveRedoPattern(NoteEditor *);
void RestoreRedoPattern(NoteEditor *);
void RefreshScoreNoteSprites(NoteEditor *);
void RefreshPatternOverview(NoteEditor *);
void SetMusicSettingSpriteFrame107(NoteEditor *, int);
void SetMusicSettingSpriteFrame10C(NoteEditor *, int);
}

#define SOUND_UNDO 15
#define SOUND_REDO 16

/* Undo button handler, after AnimateInstrumentToggleButton has flipped
 * `undone`: sets the button's callbackA4 to table entry 12, then undoes
 * (saves the pattern to backups[1], restores backups[0]) when `undone` is
 * set, or redoes (restores backups[1]) when it is clear. Redraws the track
 * icon, drum previews, score and setting sprites and plays sound 15 (undo)
 * or 16 (redo). */
extern "C" void HandleNoteEditorUndoButton(NoteEditor *editor, MusicWidget *button) {
  {
    MusicCallback callback = gNoteEditorCallbacks[12];
    callback.word[1] -= 112;
    button->callbackA4 = callback;
  }
  if (editor->undone != 0) {
    ShowTimedButtonHint(editor, button, 1, 0);
    SaveRedoPattern(editor);
    RestoreUndoPattern(editor);
  } else {
    ShowTimedButtonHint(editor, button, 2, 0);
    RestoreRedoPattern(editor);
  }
  CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
  UploadDrumPreviewTiles(&editor->picker);
  RefreshScoreNoteSprites(editor);
  RefreshPatternOverview(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetMusicSettingSpriteFrame10C(editor, 0);
  PlaySoundEffect(&editor->soundEffects, (editor->undone != 0 ? SOUND_UNDO : SOUND_REDO));
}
