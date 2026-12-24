#include "wwdiy/music_editor.h"

typedef unsigned char u8;

extern "C" {
extern u8 gTouchInput[];
extern int gMusicEditTrack, gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;
unsigned short *GetTouchHistoryEntry(void *, int touch);
int GetTouchYInMusicWidget(MusicWidget *, int touch);
void ClampInt_021de4e0(int *value, int low, int high);
void ClearMotion(u8 *);
void PushShownMotionKeyframe(u8 *, int, int, int, int, int);
void PlayMelodicTrackNote(NoteEditor *, int, int track, long slot, int, int);
void PlayDrumTrackNote(NoteEditor *, int, long drum, int, int);
void RefreshScoreNoteSprites(NoteEditor *);
void ShowDrawnNoteLabel(NoteEditor *, int slot);
int FindAvailableSoundNoteRow(NoteEditor *, int step, int drum);
void SwapNotes(signed char *, signed char *);
void RefreshDrumColumnNotes(NoteEditor *, long step);
void RefreshPatternOverview(NoteEditor *);
void DrawScoreGridTiles(NoteEditor *);
void ResetEditorIdleTimer(NoteEditor *);
void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);
void PlaySoundOnce(MusicSound *, int sound);
void ShowTrackSelectionControls(NoteEditor *);
void PasteSelectedNotes(NoteEditor *);
}

#define PATTERN (gMusicEditSong->patterns[gMusicEditPatternIndex])
#define STEP_WIDTH NOTE_EDITOR_STEP_WIDTH
#define NOTE_HEIGHT 6
#define DRUM_HEIGHT 11
#define GRID_LEFT 0x60

#pragma always_inline on
/* Both forms are needed: the retail code forms the address in two ways. */
static inline MusicPattern *Pattern() { return &gMusicEditSong->patterns[gMusicEditPatternIndex]; }

/* Handles a touch being dragged on the score `grid`; nothing while the panel
 * is held. With the drawing tool it moves the dragged note to the step and
 * note slot (or drum) under the touch, unless that step is already full,
 * animates its sprite, plays the note and redraws the score. With the
 * selection tool it either stretches the selected range to the touch or moves
 * the selection by whole steps and note slots, within the score, and drops it
 * into the pattern. */
extern "C" void DragScoreNoteOrSelection(NoteEditor *editor, MusicWidget *grid) {
  if (editor->panelWidgets[0].held)
    return;
  int touch = grid->touchId;
  short left = grid->touchLeft;
  short x = (short)(*GetTouchHistoryEntry(gTouchInput, touch) - left);
  int y = GetTouchYInMusicWidget(grid, touch);
  switch (editor->toolGroup.selected) {
  case NOTE_TOOL_DRAW: {
    int from = editor->drawStep;
    if (from == -1)
      return;
    int step = (x + GRID_LEFT) / STEP_WIDTH;
    ClampInt_021de4e0(&step, 0, 15);
    editor->drawStep = editor->firstVisibleStep + step;
    int track = gMusicEditTrack;
    if (track != MUSIC_RHYTHM_TRACK) {
      if (PATTERN.notes[track][editor->drawStep] != MUSIC_NO_NOTE)
        editor->drawStep = from;
    } else {
      if (Pattern()->drums[3][editor->drawStep] != MUSIC_NO_NOTE && Pattern()->drums[0][editor->drawStep] != MUSIC_NO_NOTE)
        editor->drawStep = from;
    }
    if (from != editor->drawStep)
      editor->blinkTime = 0;
    MusicWidget *previous = editor->drawSprite;
    editor->drawSprite = &editor->noteSprites[editor->drawStep];
    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
      int slot = (74 - y) / NOTE_HEIGHT;
      ClampInt_021de4e0(&slot, 0, 24);
      int note = slot;
      long was = PATTERN.notes[gMusicEditTrack][from];
      if (editor->drawStep != from || note != was) {
        PATTERN.notes[gMusicEditTrack][from] = MUSIC_NO_NOTE;
        PATTERN.notes[gMusicEditTrack][editor->drawStep] = note;
        short dx = (from - editor->drawStep) * STEP_WIDTH;
        short dy = (note - was) * NOTE_HEIGHT;
        if (previous) {
          dx += previous->motionX;
          dy += previous->motionY;
        }
        ClearMotion(editor->drawSprite->motion);
        PushShownMotionKeyframe(editor->drawSprite->motion, 0, -1, dx, dy, 4);
        PushShownMotionKeyframe(editor->drawSprite->motion, 8, -1, 0, 0, 0);
        editor->drawSprite->y = -note * NOTE_HEIGHT + 72;
        PlayMelodicTrackNote(editor, 11, gMusicEditTrack, note, 0, 0);
      }
      RefreshScoreNoteSprites(editor);
      ShowDrawnNoteLabel(editor, note);
    } else {
      int id = (78 - y) / DRUM_HEIGHT;
      ClampInt_021de4e0(&id, 0, 13);
      int drum = id;
      signed char *firstRow = Pattern()->drums[0];
      long was = firstRow[from];
      if (editor->drawStep != from || drum != was) {
        if (editor->drawStep != from) {
          firstRow[from] = MUSIC_NO_NOTE;
          int row = FindAvailableSoundNoteRow(editor, editor->drawStep, MUSIC_NO_NOTE);
          SwapNotes(&Pattern()->drums[row][editor->drawStep], &Pattern()->drums[0][editor->drawStep]);
        }
        Pattern()->drums[0][editor->drawStep] = drum;
        short dx = (from - editor->drawStep) * STEP_WIDTH;
        short dy = (drum - was) * NOTE_HEIGHT;
        if (previous) {
          dx += previous->motionX;
          dy += previous->motionY;
          ClearMotion(previous->motion);
          previous->motionX = 0;
          previous->motionY = 0;
        }
        ClearMotion(editor->drawSprite->motion);
        PushShownMotionKeyframe(editor->drawSprite->motion, 0, -1, dx, dy, 4);
        PushShownMotionKeyframe(editor->drawSprite->motion, 8, -1, 0, 0, 0);
        editor->drawSprite->y = -drum * DRUM_HEIGHT + 72;
        PlayDrumTrackNote(editor, 15, drum, 0, 0);
      }
      RefreshDrumColumnNotes(editor, from);
      RefreshDrumColumnNotes(editor, editor->drawStep);
    }
    RefreshPatternOverview(editor);
    DrawScoreGridTiles(editor);
    ResetEditorIdleTimer(editor);
    break;
  }
  case NOTE_TOOL_SELECT:
    switch (editor->selectState) {
    case NOTE_SELECT_STRETCHING: {
      int start = editor->touchX;
      int oldLeft = editor->selectLeft;
      int oldRight = editor->selectRight;
      if (x >= start) {
        editor->selectLeft = (start + GRID_LEFT) / STEP_WIDTH * STEP_WIDTH;
        editor->selectRight = ((x + GRID_LEFT) / STEP_WIDTH + 1) * STEP_WIDTH;
      } else {
        editor->selectRight = ((start + GRID_LEFT) / STEP_WIDTH + 1) * STEP_WIDTH;
        editor->selectLeft = (x + GRID_LEFT) / STEP_WIDTH * STEP_WIDTH;
      }
      ClampInt_021de4e0(&editor->selectLeft, 0, 192);
      ClampInt_021de4e0(&editor->selectRight, 0, 192);
      DrawScoreGridTiles(editor);
      if (editor->selectLeft != oldLeft || editor->selectRight != oldRight)
        UpdateNoteSelectionHighlight_021eaf3c(editor);
      PlaySoundOnce(&editor->sound23484, 47);
      ResetEditorIdleTimer(editor);
      break;
    }
    case NOTE_SELECT_MOVING: {
      int oldX = editor->moveX;
      int oldY = editor->moveY;
      editor->moveX = (x - editor->touchX) / STEP_WIDTH * STEP_WIDTH;
      if (gMusicEditTrack != MUSIC_RHYTHM_TRACK)
        editor->moveY = (y - editor->touchY) / NOTE_HEIGHT * NOTE_HEIGHT;
      else
        editor->moveY = (y - editor->touchY) / DRUM_HEIGHT * DRUM_HEIGHT;
      if (editor->moveX > 180 - editor->selectLeft)
        editor->moveX = 180 - editor->selectLeft;
      if (editor->moveX < 12 - editor->selectRight)
        editor->moveX = 12 - editor->selectRight;
      if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
        if (editor->moveY > 144 - editor->selectTop)
          editor->moveY = 144 - editor->selectTop;
        if (editor->moveY < -144 - editor->selectTop)
          editor->moveY = -144 - editor->selectTop;
      } else {
        if (editor->moveY > 143 - editor->selectTop)
          editor->moveY = 143 - editor->selectTop;
        if (editor->moveY < -143 - editor->selectTop)
          editor->moveY = -143 - editor->selectTop;
      }
      if (editor->moveX != oldX || editor->moveY != oldY)
        ShowTrackSelectionControls(editor);
      PasteSelectedNotes(editor);
      RefreshScoreNoteSprites(editor);
      RefreshPatternOverview(editor);
      DrawScoreGridTiles(editor);
      ResetEditorIdleTimer(editor);
      PlaySoundOnce(&editor->sound23484, 50);
      break;
    }
    }
    break;
  }
}
