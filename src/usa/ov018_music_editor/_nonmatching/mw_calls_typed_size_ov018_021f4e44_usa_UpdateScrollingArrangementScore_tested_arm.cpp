/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollingArrangementScore ov018_021f4e44_usa_UpdateScrollingArrangementScore
#define gMusicSong target_021a2c1c
#define IsArrangementPlaying target_021f7940
#define SetControlVisibility target_0200ea20
#define UpdateScrollingArrangementScore_data_021fefb0 target_021fefb0
#define UpdateScrollingArrangementScore_data_021fefbc target_021fefbc
#define gScreens target_020c94f4
#define IsArrangementHighlighting target_021f7928
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateTrackNoteIndicator target_021f706c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"

/* A 368-byte control; its sprite image starts at +200. */
struct Widget {
  u8 before[200], image[168];
};
struct Marks {
  short lane[5];
};
extern "C" {
extern const Marks UpdateScrollingArrangementScore_data_021fefb0;    /* initial marker x per lane */
extern const short target_021fef9c[];  /* first animation per lane */
extern const int UpdateScrollingArrangementScore_data_021fefbc[];    /* x offset per step of a beat */
extern MusicSong *gMusicSong;
extern u8 gScreens[];
int IsArrangementPlaying(u8 *);
int IsArrangementHighlighting(u8 *);
void SetSpriteAnimationIndex(void *, short);
void SetControlVisibility(void *, int);
void UpdateTrackNoteIndicator(u8 *, int, short, int);
}

#define INT_AT(o) (*(int *)(scene + (o)))
#define SHORT_AT(o) (*(short *)(scene + (o)))
#define scroll (*(int *)(gScreens + 0x1f4))
/* Patterns in the arrangement: the played count in mode 1, else all slots. */
#define PATTERN_COUNT(scene) \
  (IsArrangementPlaying(scene) ? (u8)gMusicSong->pattern_count : (u8)gMusicSong->pattern_slots)

#define PATTERN_TIME 0xf0000  /* playback time units per pattern */
#define PATTERN_WIDTH 192     /* pixels per pattern (8 beats of 24) */
#define BEAT_WIDTH 24
#define COLUMNS 11
#define LANES 5               /* 4 melodic tracks + rhythm */

/* Scrolls the arrangement view to the playback time at 0x1c600: works out the
 * current, previous and next pattern (stored at 0x20a4c..), moves the
 * cursor sprites at 0xda28 (probably the play cursor) until they reach x 128,
 * after which the view scrolls instead,
 * then lays out an 11-column by 5-lane grid of beat sprites from the beat
 * masks at 0x1c620 and places each lane's play marker. */
extern "C" void UpdateScrollingArrangementScore(u8 *scene) {
  int time = INT_AT(0x1c600);
  int bar = time / PATTERN_TIME;
  if (bar >= PATTERN_COUNT(scene)) {
    bar = 0;
    time = 0;
  }
  int next = bar + 1;
  if (next >= PATTERN_COUNT(scene))
    next = 0;
  int prev = bar - 1;
  if (IsArrangementPlaying(scene) || IsArrangementHighlighting(scene)) {
    if (prev < 0)
      prev = (u8)gMusicSong->pattern_count - 1;
    if (prev <= 0)
      prev = 0;
  } else if (prev < 0)
    prev = (u8)gMusicSong->pattern_slots - 1;

  int x = (time - bar * PATTERN_TIME) * PATTERN_WIDTH / PATTERN_TIME;
  if (SHORT_AT(0xda28) < 128) {
    int pos = x - scroll;
    if (pos > 128)
      pos = 128;
    SHORT_AT(0xda28) = pos;
    SHORT_AT(0xdb98) = pos;
    SHORT_AT(0xdd08) = pos - 1;
  } else
    scroll = x - 128;

  INT_AT(0x20a4c) = bar;
  INT_AT(0x20a50) = prev;
  INT_AT(0x20a54) = 0;
  INT_AT(0x20a58) = next;
  INT_AT(0x20a5c) = 0;
  INT_AT(0x20a60) = -scroll;

  /* x of the first visible column, and the song beat shown there */
  int left = 15 - scroll;
  int first;
  if (left <= BEAT_WIDTH)
    first = bar * 8;
  else {
    first = prev * 8;
    left -= PATTERN_WIDTH;
  }
  while (left < BEAT_WIDTH) {
    first++;
    left += BEAT_WIDTH;
  }

  Marks marks = UpdateScrollingArrangementScore_data_021fefb0;
  for (int col = 0; col < COLUMNS; ++col) {
    short cx = col * BEAT_WIDTH + left;
    for (int lane = 0; lane < LANES; ++lane) {
      int slot = lane * COLUMNS + col, beat = col + first;
      int bars = PATTERN_COUNT(scene);
      if (!bars)
        bars = 1;
      /* wrap around to the start of the song */
      if (beat >= (bar + 1) * 8 && beat >= bars * 8) {
        first = -col;
        beat = col + first;
      }
      int notes = (scene + lane * 192 + beat)[0x1c620]; /* beat mask */
      Widget *w = &((Widget *)(scene + 0x13204))[slot];
      if (notes) {
        SetSpriteAnimationIndex(w->image, notes + target_021fef9c[lane]);
        SetControlVisibility(w, 1);
      } else
        SetControlVisibility(w, 0);
      *(short *)(scene + slot * 368 + 0x13218) = cx;              /* w x */
      *(short *)(scene + slot * 368 + 0x1321a) = lane * 20 + 70;  /* w y */
      ((u8 *)w)[222] = 1;
      for (int bit = 0; bit < 4; ++bit) {
        if (notes & (1 << bit)) {
          if (bit + beat * 4 == INT_AT(0x1c5f0) && marks.lane[lane] == -1)
            marks.lane[lane] = UpdateScrollingArrangementScore_data_021fefbc[bit] + cx;
        } else if (scene[0x1c5d0] && bit + beat * 4 == INT_AT(0x1c5f0) && INT_AT(0x1c5cc) == 1)
          scene[0x1c5d3] = 1;
      }
    }
  }
  int active = 0;
  for (int i = 0; i < LANES; ++i)
    if ((scene + (i + 11) * 368)[0xceb4] & 8)
      active = 1;
  for (int i = 0; i < LANES; ++i)
    UpdateTrackNoteIndicator(scene, i, marks.lane[i], active);
}
