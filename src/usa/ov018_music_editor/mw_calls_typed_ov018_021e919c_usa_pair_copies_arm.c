/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollScorePageLeft ov018_021e919c_usa_pair_copies
#define DragScoreNoteOrSelection target_021e8754
#define gNoCallback target_020bfc00
#define RefreshReferenceNoteSprites target_021eaa44
#define SetControlVisibility target_0200ea20
#define ClampInt_021de4e0 target_021de4e0
#define PasteSelectedNotes target_021e9dac
#define ShowTrackSelectionControls target_021ea1b8
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshPatternOverview target_021eac94
#define SetMusicCursorPosition target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdatePlayheadSprites target_021eb160
#define UpdateScorePageButton target_021eb3a4
#define UpdateScoreBlendStep target_021eb4fc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
s32 RefreshReferenceNoteSprites(NoteEditor *);
void DragScoreNoteOrSelection(NoteEditor *, u8 *);
void SetControlVisibility(MusicWidget *, s32);
void ClampInt_021de4e0(s32 *, s32, s32);
void PasteSelectedNotes(NoteEditor *);
void ShowTrackSelectionControls(NoteEditor *);
void DrawScoreGridTiles(NoteEditor *);
void RefreshScoreNoteSprites(NoteEditor *);
void RefreshPatternOverview(NoteEditor *);
void SetMusicCursorPosition(NoteEditor *);
void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);
void UpdatePlayheadSprites(NoteEditor *);
void UpdateScorePageButton(NoteEditor *);
void UpdateScoreBlendStep(NoteEditor *);

/* Scrolls the score one step to the left (firstVisibleStep - 1, at least
 * 0); the mirror of ScrollScorePageRight. A selection is lifted before the
 * scroll and pasted again after it, the drag handler DragScoreNoteOrSelection runs
 * with listControl21C0C, and a note being drawn that scrolled out on the
 * right is dropped. At the first position the page button is switched and
 * callback94 set to the empty callback. */
void ScrollScorePageLeft(NoteEditor *editor) {
    s32 hasSelection;

    if (editor->selectFirstStep != editor->selectEndStep) {
        hasSelection = 1;
    } else {
        hasSelection = 0;
    }
    if (hasSelection != 0) {
        ShowTrackSelectionControls(editor);
    }
    editor->firstVisibleStep -= 1;
    ClampInt_021de4e0(&editor->firstVisibleStep, 0, MUSIC_STEPS - NOTE_EDITOR_VISIBLE_STEPS);
    DrawScoreGridTiles(editor);
    DragScoreNoteOrSelection(editor, editor->listControl21C0C);
    if (editor->drawStep >= editor->firstVisibleStep + NOTE_EDITOR_VISIBLE_STEPS) {
        editor->drawStep = -1;
        UpdateScoreBlendStep(editor);
        editor->drawSprite = 0;
        SetControlVisibility(&editor->noteLabel, 0);
    }
    if (hasSelection != 0) {
        PasteSelectedNotes(editor);
    }
    RefreshScoreNoteSprites(editor);
    RefreshReferenceNoteSprites(editor);
    RefreshPatternOverview(editor);
    SetMusicCursorPosition(editor);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
    if (editor->firstVisibleStep == 0) {
        UpdateScorePageButton(editor);
        editor->callback94 = gNoCallback;
    }
    UpdatePlayheadSprites(editor);
}
