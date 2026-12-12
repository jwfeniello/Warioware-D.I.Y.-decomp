/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleScoreGridNoteTouch_021e7b4c ov018_021e7b4c_usa_Function
#define gMusicEditTrack target_021a2c48
#define UpdateSoundPanelSelectionFlag target_021eb4fc
#define CopyTrackSettingsFromEditor target_021e973c
#define _s32_div_f target_020b3f68
#define ClampInt_021de4e0 target_021de4e0
#define ApplySpriteOnce target_02005bbc
#define DrawScoreGridTiles target_021ea40c
#define gMusicEditSong target_021a2c50
#define StartWidgetMotionDefault target_0200d75c
#define PlaySoundEffect target_02005ba4
#define gMusicEditPatternIndex target_021a2bac
#define IsSoundSlotEnabled target_021ec084
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e6d90 target_021e6d90
#define UpdateAnimationTimer target_0200d814
#define SetBarSpriteAndPosition target_021eb22c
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
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef int s32;
#include "wwdiy/music.h"

#define I16(p, o) (*(s16 *)((u8 *)(p) + (o)))

extern "C" int IsSoundSlotEnabled(void *);
extern "C" void CopyTrackSettingsFromEditor(void *);
extern "C" u16 *GetTouchHistoryEntry(void *, int);
extern "C" int GetTouchYRelative_021e6d90(void *, int);
extern "C" int _s32_div_f(int, int);
extern "C" void ClampInt_021de4e0(int *, int, int);
extern "C" void DrawScoreGridTiles(void *);
extern "C" void UpdateSoundPanelSelectionFlag(void *);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void StartWidgetMotionDefault(void *, int, int, int, int, int);
extern "C" void SetBarSpriteAndPosition(void *, int);
extern "C" void PlayMelodicTrackNote(void *, int, int, int, int, int);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void ApplySpriteOnce(void *, int);
extern "C" void StopSoundHandle_02005be0(void *, int);
extern "C" int FindAvailableSoundNoteRow(void *, int, int);
extern "C" void SwapBytes(u8 *, u8 *);
extern "C" void PlayDrumTrackNote(void *, int, int, int, int);
extern "C" void RemoveDuplicateDrumNotes(void *, int);
extern "C" void RevertPendingScoreEdit(void *);
extern "C" void StartPanelScrollTracks(void *);
extern "C" void PositionScrollWidget_021e9894(void *);
extern "C" void UpdateNoteSelectionHighlight_021eaf3c(void *);
extern "C" void RefreshScoreNoteSprites(void *);
extern "C" void target_021eac94(void *);
extern "C" u8 target_020c97d8[];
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

struct Sub24 { u8 b[0x10]; };
struct Entry {
  u8 pad0[0x16];
  s16 y;
  u8 pad18[0xc];
  Sub24 anim;
  u8 rest[0x170 - 0x34];
};
/* The music editor (fields used here). */
struct MusicEditor {
  u8 pad0[0x26c2];
  s16 tool;                 /* 0x26C2 0 draw, 1 erase, 2 select (from use here) */
  u8 pad26c4[0x4b8d - 0x26c4];
  u8 f0 : 6;
  u8 busy : 1;
  u8 f7 : 1;
  u8 pad4b8e[0xb08c - 0x4b8e];
  Entry stepSprites[0x100]; /* 0xB08C note sprite per step (y at 0x16) */
  u8 pad2208c[0x2347c - (0xb08c + 0x100 * 0x170)];
  u8 sndA[8];               /* 0x2347C sound effect player */
  u8 sndB[8];               /* 0x23484 second sound player */
  u8 pad2348c[0x2b744 - 0x2348c];
  s32 selectState;          /* 0x2B744 select tool: 1 started, 2 selected, 3 dragging (probably) */
  s32 pad748;
  s32 firstVisibleStep;     /* 0x2B74C step in the grid's first visible column */
  s32 pad750;
  s32 editStep;             /* 0x2B754 step being drawn, -1 if none */
  Entry *editSprite;        /* 0x2B758 &stepSprites[editStep] */
  s32 pad75c[2];
  s32 f764;
  u8 f768;
  u8 f769;
  u8 pad76a[6];
  u8 undoSaved;             /* 0x2B770 set once CopyTrackSettingsFromEditor ran during an erase */
  u8 touchHandled;          /* 0x2B771 */
  u8 pad772[2];
  s32 f774;
  u8 pad778[0x2bef8 - 0x2b778];
  s32 selectTouchX;         /* 0x2BEF8 touch position when the selection started */
  s32 selectTouchY;
  s32 selectLeft;           /* 0x2BF00 selection rectangle in grid pixels */
  s32 selectTop;
  s32 selectRight;
  s32 selectBottom;
  s32 f10;
  s32 f14;
  s32 selectTrack;          /* 0x2BF18 track the selection was made on */
};

/* The pattern being edited. */
#define EDIT() (&gMusicEditSong[gMusicEditPatternIndex])
/* drums[row][step] of the pattern being edited. The retail code adds the
 * step to the record address first. */
#define EDIT_DRUM(row, step) (((SongPatternView *)((u8 *)EDIT() + (step)))->drums[row][0])

/* Handles a touch on the note grid (16 visible columns of 12 pixels, one per
 * step from firstVisibleStep). With the draw tool, sets the note (6 pixels per
 * slot, 0-24) or puts the drum hit (11 pixels per drum, 0-13) in row 0 of the
 * step, moving what was there to a free row, and plays it. With the erase
 * tool, removes the touched note or drum. With the select tool, starts a
 * one-column selection, or starts dragging an existing selection if the touch
 * is inside it (otherwise the pending edit is reverted). */
extern "C" void HandleScoreGridNoteTouch_021e7b4c(MusicEditor *editor, u8 *touch) {
  if (IsSoundSlotEnabled(editor) != 0)
    return;
  if (editor->busy || editor->touchHandled != 0)
    return;
  editor->touchHandled = 1;
  if (editor->tool == 0)
    CopyTrackSettingsFromEditor(editor);
  int touchId = touch[0x1e];
  int widgetX = I16(touch, 0x10);
  u16 *hp = GetTouchHistoryEntry(target_020c97d8, touchId);
  int touchX = (s16)(*hp - widgetX);
  int touchY = GetTouchYRelative_021e6d90(touch, touchId);
  int clampedColumn;
  int column;
  int slot;
  int drum;
  column = _s32_div_f(touchX + 0x60, 0xc);
  ClampInt_021de4e0(&column, 0, 0xf);
  clampedColumn = column;
  int step = editor->firstVisibleStep + column;
  ClampInt_021de4e0(&clampedColumn, 0, 0x1f);
  if (gMusicEditTrack != 4) { /* melodic track */
    slot = _s32_div_f(0x4a - touchY, 6);
    ClampInt_021de4e0(&slot, 0, 0x18);
    int tool = editor->tool;
    int oldSlot = EDIT()->notes[gMusicEditTrack][step];
    int newSlot = slot;
    switch (tool) {
    case 0:
      editor->editStep = step;
      DrawScoreGridTiles(editor);
      UpdateSoundPanelSelectionFlag(editor);
      EDIT()->notes[gMusicEditTrack][editor->editStep] = newSlot;
      editor->editSprite = &editor->stepSprites[editor->editStep];
      editor->editSprite->y = -newSlot * 6 + 0x48;
      if (oldSlot != MUSIC_NO_NOTE) {
        UpdateAnimationTimer(&editor->editSprite->anim);
        StartWidgetMotionDefault(&editor->editSprite->anim, 0, -1, 0, (s16)((newSlot - oldSlot) * 6), 4);
        StartWidgetMotionDefault(&editor->editSprite->anim, 8, -1, 0, 0, 0);
      }
      SetBarSpriteAndPosition(editor, newSlot);
      PlayMelodicTrackNote(editor, 0xb, gMusicEditTrack, newSlot, 0, 0);
      break;
    case 1:
      if (newSlot == oldSlot) {
        PlaySoundEffect(editor->sndA, 0x57);
        if (editor->undoSaved == 0) {
          CopyTrackSettingsFromEditor(editor);
          editor->undoSaved = 1;
        }
        EDIT()->notes[gMusicEditTrack][step] = MUSIC_NO_NOTE;
      }
      ApplySpriteOnce(editor->sndB, 0x56);
      break;
    case 2:
      break;
    }
  } else {
    drum = _s32_div_f(0x4e - touchY, 0xb);
    ClampInt_021de4e0(&drum, 0, 0xd);
    int newDrum = drum;
    int row = FindAvailableSoundNoteRow(editor, step, newDrum);
    switch (editor->tool) {
    case 0:
      if (row == -1) {
        editor->editStep = -1;
        return;
      }
      MusicPattern *pattern = &((MusicPattern *)gMusicEditSong->notes)[gMusicEditPatternIndex];
      SwapBytes((u8 *)&pattern->drums[row][step], (u8 *)&pattern->drums[0][step]);
      editor->editStep = step;
      DrawScoreGridTiles(editor);
      UpdateSoundPanelSelectionFlag(editor);
      EDIT()->drums[0][editor->editStep] = newDrum;
      editor->editSprite = &editor->stepSprites[editor->editStep];
      editor->editSprite->y = -newDrum * 0xb + 0x48;
      PlayDrumTrackNote(editor, 0xf, newDrum, 0, 0);
      editor->f764 = 0;
      break;
    case 1:
      int found = 0;
      for (int i = 0; i < 4; i++) {
        if (newDrum != MUSIC_NO_NOTE && newDrum == EDIT_DRUM(i, step)) {
          if (editor->undoSaved == 0) {
            CopyTrackSettingsFromEditor(editor);
            editor->undoSaved = 1;
          }
          EDIT_DRUM(i, step) = MUSIC_NO_NOTE;
          found = 1;
        }
      }
      if (found) {
        PlaySoundEffect(editor->sndA, 0x57);
        RemoveDuplicateDrumNotes(editor, step);
      }
      ApplySpriteOnce(editor->sndB, 0x56);
      break;
    }
  }
  if (editor->tool == 2) {
    UpdateSoundPanelSelectionFlag(editor);
    switch (editor->selectState) {
    case 1:
    case 3:
      break;
    case 2: {
      int selectLeft = editor->selectLeft;
      int selectTop = editor->selectTop;
      int selectRight = editor->selectRight;
      int selectBottom = editor->selectBottom;
      int gridX = touchX + 0x60;
      int gridY = touchY + 0x4c;
      if (gridX >= selectLeft && gridX <= selectRight && gridY >= selectTop && gridY <= selectBottom) {
        editor->selectTouchX = touchX;
        editor->selectTouchY = touchY;
        editor->selectState = 3;
        ApplySpriteOnce(editor->sndB, 0x32);
      } else {
        RevertPendingScoreEdit(editor);
        UpdateSoundPanelSelectionFlag(editor);
        editor->f774 = 0;
        StartPanelScrollTracks(editor);
      }
      break;
    }
    default: {
      editor->f769 = 1;
      editor->selectTrack = gMusicEditTrack;
      editor->selectState = 1;
      editor->selectTouchX = touchX;
      editor->selectTouchY = touchY;
      int selColumn = _s32_div_f(editor->selectTouchX + 0x60, 0xc);
      int selX = selColumn * 0xc;
      editor->selectLeft = selX;
      editor->selectRight = selX + 0xc;
      editor->selectTop = 0;
      editor->selectBottom = 0x98;
      editor->f10 = 0;
      editor->f14 = 0;
      PositionScrollWidget_021e9894(editor);
      DrawScoreGridTiles(editor);
      UpdateSoundPanelSelectionFlag(editor);
      UpdateNoteSelectionHighlight_021eaf3c(editor);
      StopSoundHandle_02005be0(editor->sndB, 0);
      ApplySpriteOnce(editor->sndB, 0x2f);
      break;
    }
    }
  }
  RefreshScoreNoteSprites(editor);
  target_021eac94(editor);
}
