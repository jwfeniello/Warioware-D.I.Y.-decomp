/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollScorePageRight ov018_021e9080_usa_ghidra_callback
#define ShowTrackSelectionControls target_021ea1b8_a1
#define UpdateScorePageButton target_021eb3a4_a1
#define RefreshReferenceNoteSprites target_021eaa44_a1
#define DragScoreNoteOrSelection target_021e8754_a2
#define SetControlVisibility target_0200ea20_a2
#define ClampInt_021de4e0 target_021de4e0_a3
#define PasteSelectedNotes target_021e9dac_a1
#define DrawScoreGridTiles target_021ea40c_a1
#define RefreshScoreNoteSprites target_021ea7ec_a1
#define RefreshPatternOverview target_021eac94_a1
#define SetMusicCursorPosition target_021eaf00_a1
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c_a1
#define UpdatePlayheadSprites target_021eb160_a1
#define UpdateScoreBlendStep target_021eb4fc_a1
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 RefreshReferenceNoteSprites(NoteEditor *);
extern "C" void DragScoreNoteOrSelection(NoteEditor *, u8 *);
extern "C" void SetControlVisibility(MusicWidget *, s32);
extern "C" void ClampInt_021de4e0(s32 *, s32, s32);
extern "C" void PasteSelectedNotes(NoteEditor *);
extern "C" void ShowTrackSelectionControls(NoteEditor *);
extern "C" void DrawScoreGridTiles(NoteEditor *);
extern "C" void RefreshScoreNoteSprites(NoteEditor *);
extern "C" void RefreshPatternOverview(NoteEditor *);
extern "C" void SetMusicCursorPosition(NoteEditor *);
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);
extern "C" void UpdatePlayheadSprites(NoteEditor *);
extern "C" void UpdateScorePageButton(NoteEditor *);
extern "C" void UpdateScoreBlendStep(NoteEditor *);

/* The last page: firstVisibleStep 16 shows steps 16-31. */
#define LAST_FIRST_STEP (MUSIC_STEPS - NOTE_EDITOR_VISIBLE_STEPS)

/* Scrolls the score one step to the right (firstVisibleStep + 1, at most
 * 16) and redraws it. A selection (selectFirstStep != selectEndStep) is
 * lifted before the scroll (ShowTrackSelectionControls) and pasted again
 * after it. The drag handler target_021e8754 runs with listControl21C0C,
 * which is probably the grid's touch control. A note being drawn that
 * scrolled out on the left is dropped. At the last position the page
 * button widgets314C[8] is switched (UpdateScorePageButton) and
 * callback94 cleared. */
extern "C" void ScrollScorePageRight(NoteEditor *editor)
{
  bool hasSelection;

  hasSelection = editor->selectFirstStep != editor->selectEndStep;
  if (hasSelection) {
    ShowTrackSelectionControls(editor);
  }
  editor->firstVisibleStep = editor->firstVisibleStep + 1;
  ClampInt_021de4e0(&editor->firstVisibleStep, 0, LAST_FIRST_STEP);
  DrawScoreGridTiles(editor);
  DragScoreNoteOrSelection(editor, editor->listControl21C0C);
  if (editor->drawStep < editor->firstVisibleStep) {
    editor->drawStep = -1;
    UpdateScoreBlendStep(editor);
    editor->drawSprite = 0;
    SetControlVisibility(&editor->noteLabel, 0);
  }
  if (hasSelection) {
    PasteSelectedNotes(editor);
  }
  RefreshScoreNoteSprites(editor);
  RefreshReferenceNoteSprites(editor);
  RefreshPatternOverview(editor);
  SetMusicCursorPosition(editor);
  UpdateNoteSelectionHighlight_021eaf3c(editor);
  if (editor->firstVisibleStep == LAST_FIRST_STEP) {
    UpdateScorePageButton(editor);
    *reinterpret_cast<Callback *>(&editor->callback94) = 0;
  }
  UpdatePlayheadSprites(editor);
}
