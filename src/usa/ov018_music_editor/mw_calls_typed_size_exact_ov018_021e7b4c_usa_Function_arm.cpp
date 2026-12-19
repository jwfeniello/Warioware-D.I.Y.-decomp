/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreGridNoteTouch_021e7b4c ov018_021e7b4c_usa_Function
#define gMusicEditTrack target_021a2c48
#define UpdateScoreBlendStep target_021eb4fc
#define _s32_div_f target_020b3f68
#define ClampInt_021de4e0 target_021de4e0
#define PlaySoundOnce target_02005bbc
#define SaveUndoPattern target_021e973c
#define DrawScoreGridTiles target_021ea40c
#define gMusicEditSong target_021a2c50
#define GetTouchHistoryEntry target_02005950
#define PushShownMotionKeyframe target_0200d75c
#define PlaySoundEffect target_02005ba4
#define gMusicEditPatternIndex target_021a2bac
#define IsEditedPatternLocked target_021ec084
#define GetTouchYRelative_021e6d90 target_021e6d90
#define ClearMotion target_0200d814
#define ShowDrawnNoteLabel target_021eb22c
#define PlayMelodicTrackNote target_021eb994
#define StopSoundHandle_02005be0 target_02005be0
#define FindAvailableSoundNoteRow target_021ec028
#define SwapBytes target_021e81bc
#define PlayDrumTrackNote target_021ebb68
#define RemoveDuplicateDrumNotes target_021eb550
#define RevertPendingScoreEdit target_021e9fbc
#define StartPanelScrollTracks target_021e01e4
#define PositionScrollWidget_021e9894 target_021e9894
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshPatternOverview target_021eac94
#define gTouchInput target_020c97d8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;
#include "wwdiy/music_editor.h"

extern "C" int IsEditedPatternLocked(NoteEditor *);
extern "C" void SaveUndoPattern(NoteEditor *);
extern "C" u16 *GetTouchHistoryEntry(void *, int);
extern "C" int GetTouchYRelative_021e6d90(MusicWidget *, int);
extern "C" int _s32_div_f(int, int);
extern "C" void ClampInt_021de4e0(int *, int, int);
extern "C" void DrawScoreGridTiles(NoteEditor *);
extern "C" void UpdateScoreBlendStep(NoteEditor *);
extern "C" void ClearMotion(void *);
extern "C" void PushShownMotionKeyframe(void *, int, int, int, int, int);
extern "C" void ShowDrawnNoteLabel(NoteEditor *, int);
extern "C" void PlayMelodicTrackNote(NoteEditor *, int, int, int, int, int);
extern "C" void PlaySoundEffect(MusicSound *, int);
extern "C" void PlaySoundOnce(MusicSound *, int);
extern "C" void StopSoundHandle_02005be0(MusicSound *, int);
extern "C" int FindAvailableSoundNoteRow(NoteEditor *, int, int);
extern "C" void SwapBytes(u8 *, u8 *);
extern "C" void PlayDrumTrackNote(NoteEditor *, int, int, int, int);
extern "C" void RemoveDuplicateDrumNotes(NoteEditor *, int);
extern "C" void RevertPendingScoreEdit(NoteEditor *);
extern "C" void StartPanelScrollTracks(NoteEditor *);
extern "C" void PositionScrollWidget_021e9894(NoteEditor *);
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);
extern "C" void RefreshScoreNoteSprites(NoteEditor *);
extern "C" void RefreshPatternOverview(NoteEditor *);
extern "C" u8 gTouchInput[]; /* touch state passed to GetTouchHistoryEntry */
extern "C" int gMusicEditTrack;
/* gMusicEditSong seen as an array of pattern-sized records that start at the
 * song itself: record n holds the notes and drums of patterns[n] after the
 * 7-byte song header. Declaring the global with this type instead of
 * MusicSong * is needed to match (the retail code adds the pattern offset to
 * the song address before adding 7). */
struct SongPatternView {
  u8 songHeader[MUSIC_SONG_PATTERNS_OFFSET];
  s8 notes[MUSIC_MELODIC_TRACKS][MUSIC_STEPS];
  s8 drums[MUSIC_DRUM_ROWS][MUSIC_STEPS];
  u8 rest[sizeof(MusicPattern) - MUSIC_SONG_PATTERNS_OFFSET - MUSIC_PATTERN_VOLUME_OFFSET];
};
extern "C" SongPatternView *gMusicEditSong;
extern "C" int gMusicEditPatternIndex;

/* The pattern being edited. */
#define EDIT() (&gMusicEditSong[gMusicEditPatternIndex])
/* drums[row][step] of the pattern being edited. The retail code adds the
 * step to the record address first. */
#define EDIT_DRUM(row, step) (((SongPatternView *)((u8 *)EDIT() + (step)))->drums[row][0])

/* Score grid geometry. The touch x is relative to the grid's centre, 96 px
 * right of its left edge; the grid is 152 px high. */
#define GRID_HALF_WIDTH 0x60
#define GRID_HEIGHT 0x98
#define NOTE_ROW_HEIGHT 6  /* pixels per note slot */
#define DRUM_ROW_HEIGHT 11 /* pixels per drum */

#define SOUND_ERASE 0x57

/* Handles a touch on the note grid (16 visible columns of 12 pixels, one per
 * step from firstVisibleStep). With the draw tool, sets the note (6 pixels per
 * slot, 0-24) or puts the drum hit (11 pixels per drum, 0-13) in row 0 of the
 * step, moving what was there to a free row, and plays it. With the erase
 * tool, removes the touched note or drum. With the select tool, starts a
 * one-column selection, or starts moving an existing selection if the touch
 * is inside it (otherwise the pending edit is reverted). Ignored while
 * editing is locked, while panelWidgets[0].held is set and until the
 * stylus is lifted (gridTouched). */
extern "C" void HandleScoreGridNoteTouch_021e7b4c(NoteEditor *editor, MusicWidget *grid) {
  if (IsEditedPatternLocked(editor) != 0)
    return;
  if (editor->panelWidgets[0].held || editor->gridTouched != 0)
    return;
  editor->gridTouched = 1;
  if (editor->toolGroup.selected == NOTE_TOOL_DRAW)
    SaveUndoPattern(editor);
  int touchId = grid->touchId;
  int gridX = grid->touchLeft;
  u16 *history = GetTouchHistoryEntry(gTouchInput, touchId);
  int touchX = (s16)(*history - gridX);
  int touchY = GetTouchYRelative_021e6d90(grid, touchId);
  int clampedColumn;
  int column;
  int slot;
  int drum;
  column = _s32_div_f(touchX + GRID_HALF_WIDTH, NOTE_EDITOR_STEP_WIDTH);
  ClampInt_021de4e0(&column, 0, NOTE_EDITOR_VISIBLE_STEPS - 1);
  clampedColumn = column;
  int step = editor->firstVisibleStep + column;
  ClampInt_021de4e0(&clampedColumn, 0, MUSIC_STEPS - 1);
  if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
    slot = _s32_div_f(0x4a - touchY, NOTE_ROW_HEIGHT);
    ClampInt_021de4e0(&slot, 0, MUSIC_NOTE_SLOTS - 1);
    int tool = editor->toolGroup.selected;
    int oldSlot = EDIT()->notes[gMusicEditTrack][step];
    int newSlot = slot;
    switch (tool) {
    case NOTE_TOOL_DRAW:
      editor->drawStep = step;
      DrawScoreGridTiles(editor);
      UpdateScoreBlendStep(editor);
      EDIT()->notes[gMusicEditTrack][editor->drawStep] = newSlot;
      editor->drawSprite = &editor->noteSprites[editor->drawStep];
      editor->drawSprite->y = -newSlot * NOTE_ROW_HEIGHT + 0x48;
      if (oldSlot != MUSIC_NO_NOTE) {
        /* Slide the sprite from the old slot to the new one. */
        ClearMotion(&editor->drawSprite->motion);
        PushShownMotionKeyframe(&editor->drawSprite->motion, 0, -1, 0, (s16)((newSlot - oldSlot) * NOTE_ROW_HEIGHT), 4);
        PushShownMotionKeyframe(&editor->drawSprite->motion, 8, -1, 0, 0, 0);
      }
      ShowDrawnNoteLabel(editor, newSlot);
      PlayMelodicTrackNote(editor, 0xb, gMusicEditTrack, newSlot, 0, 0);
      break;
    case NOTE_TOOL_ERASE:
      if (newSlot == oldSlot) {
        PlaySoundEffect(&editor->soundEffects, SOUND_ERASE);
        if (editor->eraseBackedUp == 0) {
          SaveUndoPattern(editor);
          editor->eraseBackedUp = 1;
        }
        EDIT()->notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
      }
      PlaySoundOnce(&editor->sound23484, 0x56);
      break;
    case NOTE_TOOL_SELECT:
      break;
    }
  } else {
    drum = _s32_div_f(0x4e - touchY, DRUM_ROW_HEIGHT);
    ClampInt_021de4e0(&drum, 0, MUSIC_DRUM_IDS - 1);
    int newDrum = drum;
    int row = FindAvailableSoundNoteRow(editor, step, newDrum);
    switch (editor->toolGroup.selected) {
    case NOTE_TOOL_DRAW:
      if (row == -1) {
        editor->drawStep = -1;
        return;
      }
      /* Move the hit in row 0 to the free row, then draw into row 0. */
      MusicPattern *pattern = &((MusicPattern *)gMusicEditSong->notes)[gMusicEditPatternIndex];
      SwapBytes((u8 *)&pattern->drums[row][step], (u8 *)&pattern->drums[0][step]);
      editor->drawStep = step;
      DrawScoreGridTiles(editor);
      UpdateScoreBlendStep(editor);
      EDIT()->drums[0][editor->drawStep] = newDrum;
      editor->drawSprite = &editor->noteSprites[editor->drawStep];
      editor->drawSprite->y = -newDrum * DRUM_ROW_HEIGHT + 0x48;
      PlayDrumTrackNote(editor, 0xf, newDrum, 0, 0);
      editor->blinkTime = 0;
      break;
    case NOTE_TOOL_ERASE:
      int found = 0;
      for (int i = 0; i < MUSIC_DRUM_ROWS; i++) {
        if (newDrum != MUSIC_NO_NOTE && newDrum == EDIT_DRUM(i, step)) {
          if (editor->eraseBackedUp == 0) {
            SaveUndoPattern(editor);
            editor->eraseBackedUp = 1;
          }
          EDIT_DRUM(i, step) = MUSIC_NO_NOTE;
          found = 1;
        }
      }
      if (found) {
        PlaySoundEffect(&editor->soundEffects, SOUND_ERASE);
        RemoveDuplicateDrumNotes(editor, step);
      }
      PlaySoundOnce(&editor->sound23484, 0x56);
      break;
    }
  }
  if (editor->toolGroup.selected == NOTE_TOOL_SELECT) {
    UpdateScoreBlendStep(editor);
    switch (editor->selectState) {
    case NOTE_SELECT_STRETCHING:
    case NOTE_SELECT_MOVING:
      break;
    case NOTE_SELECT_SELECTED: {
      int selectLeft = editor->selectLeft;
      int selectTop = editor->selectTop;
      int selectRight = editor->selectRight;
      int selectBottom = editor->selectBottom;
      int pixelX = touchX + GRID_HALF_WIDTH;
      int pixelY = touchY + 0x4c;
      if (pixelX >= selectLeft && pixelX <= selectRight && pixelY >= selectTop && pixelY <= selectBottom) {
        /* Touched inside the selection: start moving it. */
        editor->touchX = touchX;
        editor->touchY = touchY;
        editor->selectState = NOTE_SELECT_MOVING;
        PlaySoundOnce(&editor->sound23484, 0x32);
      } else {
        RevertPendingScoreEdit(editor);
        UpdateScoreBlendStep(editor);
        editor->trackListShift = 0;
        StartPanelScrollTracks(editor);
      }
      break;
    }
    default: {
      /* Start a new selection: one column, the full grid height. */
      editor->blendStep = 1;
      editor->selectTrack = gMusicEditTrack;
      editor->selectState = NOTE_SELECT_STRETCHING;
      editor->touchX = touchX;
      editor->touchY = touchY;
      int selColumn = _s32_div_f(editor->touchX + GRID_HALF_WIDTH, NOTE_EDITOR_STEP_WIDTH);
      int selX = selColumn * NOTE_EDITOR_STEP_WIDTH;
      editor->selectLeft = selX;
      editor->selectRight = selX + NOTE_EDITOR_STEP_WIDTH;
      editor->selectTop = 0;
      editor->selectBottom = GRID_HEIGHT;
      editor->moveX = 0;
      editor->moveY = 0;
      PositionScrollWidget_021e9894(editor);
      DrawScoreGridTiles(editor);
      UpdateScoreBlendStep(editor);
      UpdateNoteSelectionHighlight_021eaf3c(editor);
      StopSoundHandle_02005be0(&editor->sound23484, 0);
      PlaySoundOnce(&editor->sound23484, 0x2f);
      break;
    }
    }
  }
  RefreshScoreNoteSprites(editor);
  RefreshPatternOverview(editor);
}
