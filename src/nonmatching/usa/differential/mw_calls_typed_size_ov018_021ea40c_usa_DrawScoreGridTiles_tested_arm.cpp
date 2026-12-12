/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScoreGridTiles ov018_021ea40c_usa_DrawScoreGridTiles
#define GetTilemapCell target_0200967c
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define GetTilemapCellAddress target_020099ec
#define gMessageBank target_021a2760
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/music.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int), SetMusicSettingSpriteFrame10C(u8 *, int),
    SetPromptTextImmediate(u8 *, int), SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *),
    PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
extern u8 target_021a0ad0[];
u16 *GetTilemapCellAddress(u8 *, int, int);
u16 GetTilemapCell(u8 *, int, int);
}

#define VISIBLE_STEPS 16
#define FIRST_VISIBLE_STEP (*(int *)(editor + 0x2b74c))
#define CURSOR_STEP (*(int *)(editor + 0x2b754))

/* Kinds of grid column, used to pick tiles */
#define COLUMN_FILLED 0  /* step is full */
#define COLUMN_CURSOR 1
#define COLUMN_EMPTY 2

/* Redraws the background tiles of the 16 visible score steps. Each step is
 * marked as the cursor column, full or not (a melodic step is full when it
 * has a note; a rhythm step when drum rows 0 and 3 both have a hit, which
 * with hits packed into the lowest rows means all four); if the halfword at
 * 0x26c2 (the entry chosen in the list at 0x25ec) is
 * nonzero every step counts as empty. Pairs of steps are then drawn as three
 * 19-tile-high columns into the tilemap target_021a0ad0, using tiles from
 * the set at editor+0x2588. */
extern "C" void DrawScoreGridTiles(u8 *editor) {
  int marks[VISIBLE_STEPS];
  int prev = 0;
  {
    int i = 0;
    if (i < VISIBLE_STEPS) {
      do {
        marks[i] = COLUMN_EMPTY;
        ++i;
      } while (i < VISIBLE_STEPS);
    }
  }
  /* The pattern is indexed as one flat byte array: writing notes[track][step]
   * and drums[row][step] compiles differently. */
  signed char *notes = gMusicEditSong->patterns[gMusicEditPatternIndex].notes[0];
  if (*(short *)(editor + 0x26c2) == 0) {
    int first = FIRST_VISIBLE_STEP;
    if (gMusicEditTrack != 4) {
      for (int i = 0; i < VISIBLE_STEPS; ++i) {
        if (CURSOR_STEP == first + i)
          marks[i] = COLUMN_CURSOR;
        else if (notes[gMusicEditTrack * MUSIC_STEPS + first + i] == MUSIC_NO_NOTE)
          marks[i] = COLUMN_EMPTY;
        else
          marks[i] = COLUMN_FILLED;
      }
    } else
      for (int i = 0; i < VISIBLE_STEPS; ++i) {
        if (CURSOR_STEP == first + i)
          marks[i] = COLUMN_CURSOR;
        /* drums[3][step] and drums[0][step] */
        else if (notes[first + i + MUSIC_PATTERN_DRUMS_OFFSET + 3 * MUSIC_STEPS] != MUSIC_NO_NOTE &&
                 notes[first + i + MUSIC_PATTERN_DRUMS_OFFSET] != MUSIC_NO_NOTE)
          marks[i] = COLUMN_FILLED;
        else
          marks[i] = COLUMN_EMPTY;
      }
  }
  u16 *column = GetTilemapCellAddress(target_021a0ad0, 3, 1);
  u16 stride = *(u16 *)(target_021a0ad0 + 10);
  for (int i = 0; i < VISIBLE_STEPS / 2; ++i) {
    int step = FIRST_VISIBLE_STEP + 2 * i;
    int cursor = CURSOR_STEP;
    int left = prev + (step == cursor ? COLUMN_CURSOR : marks[2 * i]) * 3;
    prev = (step + 1 == cursor) ? COLUMN_CURSOR : marks[2 * i + 1];
    int mid = (step == cursor ? COLUMN_CURSOR : marks[2 * i]) * 3 + prev;
    u16 a = GetTilemapCell(editor + 0x2588, 0, left), b = GetTilemapCell(editor + 0x2588, 1, mid),
        c = GetTilemapCell(editor + 0x2588, 2, prev);
    u16 *dst = column;
    for (int j = 0; j < 19; ++j) {
      dst[0] = a;
      dst[1] = b;
      dst[2] = c;
      dst += stride;
    }
    column += 3;
  }
}
