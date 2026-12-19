/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollArrangementBeatStrip ov018_021f574c_usa_Function
#define gMusicSong target_021a2c1c
#define _s32_div_f target_020b3f68
#define IsArrangementPlaying target_021f7940
#define SetControlVisibility target_0200ea20
#define UpdateTrackNoteIndicator target_021f706c
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define ScrollArrangementBeatStrip_data_021fef92 target_021fef92
#define ScrollArrangementBeatStrip_data_021fefdc target_021fefdc
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
#include "wwdiy/music_editor.h"

extern "C" {
int _s32_div_f(int, int);
int IsArrangementPlaying(ArrangementScene *);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void UpdateTrackNoteIndicator(ArrangementScene *, int, int, int);
extern MusicSong *gMusicSong;
/* Background layer settings; +0x1F4 is the sub screen's x scroll
 * (docs/microgame_editor.md). */
extern u8 gScreens[];
extern const s16 ScrollArrangementBeatStrip_data_021fef92[]; /* start x of each track's play marker; -1 is none */
extern const s16 target_021fef9c[]; /* first beat mark animation per track */
extern const int ScrollArrangementBeatStrip_data_021fefdc[]; /* x offset of each step inside a beat mark */
}

#define BG_SCROLL_X(settings) (*(int *)((u8 *)(settings) + 0x1f4))
#define PATTERN_PIXELS 192 /* width of one pattern on the strip */
#define BEAT_PIXELS 24
#define MARK_COLUMNS 11    /* beat mark columns on screen */
#define NOTE_INDICATOR 11  /* widgetsCE94[11 + track] */

/* Bit 3 of a widget's flags. */
struct WidgetFlags {
  u8 low : 3, bit3 : 1, high : 4;
};
/* Play marker position per track, -1 for none. */
struct TrackMarks {
  s16 x[MUSIC_TRACKS];
};

/* Next pattern after `v` in the strip: wraps to 0 past pattern_count
 * (and the pattern being played) while playing, else past pattern_slots. */
#define WRAP_NEXT(v)                                                           \
  do {                                                                         \
    if (IsArrangementPlaying(scene)) {                                           \
      if (v > total && v >= (u8)gMusicSong->pattern_count)                     \
        v = 0;                                                                 \
    } else if (v >= (u8)gMusicSong->pattern_slots) {                           \
      v = 0;                                                                   \
    }                                                                          \
  } while (0)

/* Scrolls the beat strip of the arrangement scene with shownTime: works
 * out the current, previous and next two patterns (wrapping at
 * pattern_slots, or at pattern_count while playing), stores them with the
 * scroll offset in barDrawArgs and sets the sub screen's x scroll. Then,
 * for 11 beat columns x 5 tracks, shows each beat mark with the animation
 * for its step bits (beatMasks) or hides it, and moves it to its column.
 * The first step bit of a track that is the step being played
 * (timing.step) gives that track's play marker x (UpdateTrackNoteIndicator).
 * While gridFlags[0] is set and the scene is playing, reaching a step
 * without a note sets gridFlags[3]. */
extern "C" void ScrollArrangementBeatStrip(ArrangementScene *scene) {
  int pos = scene->shownTime;
  int page = _s32_div_f(pos, MUSIC_PATTERN_TIME);
  int total = _s32_div_f(scene->timing.position, MUSIC_PATTERN_TIME);
  int next = page + 1;
  WRAP_NEXT(next);
  int next2 = next + 1;
  WRAP_NEXT(next2);
  int prev = page - 1;
  if (IsArrangementPlaying(scene)) {
    if (prev < 0)
      prev = (u8)gMusicSong->pattern_count - 1;
    if (prev <= 0)
      prev = 0;
  } else {
    if (prev < 0)
      prev = (u8)gMusicSong->pattern_slots - 1;
  }
  int frac = _s32_div_f((pos - page * MUSIC_PATTERN_TIME) * PATTERN_PIXELS, MUSIC_PATTERN_TIME);
  int scroll = scene->widgetsCE94[8].x;
  BG_SCROLL_X(gScreens) = frac - scroll;
  scene->barDrawArgs[0] = page;
  scene->barDrawArgs[1] = prev;
  scene->barDrawArgs[2] = 0;
  scene->barDrawArgs[3] = next;
  scene->barDrawArgs[4] = next2;
  scene->barDrawArgs[5] = scroll - frac;
  int x = 0xf - BG_SCROLL_X(gScreens);
  int beat;
  if (x <= BEAT_PIXELS) {
    beat = page * MUSIC_BEATS;
  } else {
    beat = prev * MUSIC_BEATS;
    x -= PATTERN_PIXELS;
  }
  for (;;) {
    if (x >= BEAT_PIXELS)
      break;
    beat++;
    x += BEAT_PIXELS;
  }
  int idx, wrapBeat, columnX;
  MusicWidget *mark;
  TrackMarks marks = *(const TrackMarks *)ScrollArrangementBeatStrip_data_021fef92;
  for (int i = 0; i < MARK_COLUMNS; i++) {
    columnX = i * BEAT_PIXELS + x;
    wrapBeat = -i;
    for (int track = 0; track < MUSIC_TRACKS; track++) {
      idx = track * MARK_COLUMNS + i;
      int column = i + beat;
      int limit = (u8)gMusicSong->pattern_count;
      if (IsArrangementPlaying(scene)) {
        if (total + 1 > limit)
          limit = total + 1;
      } else {
        limit = (u8)gMusicSong->pattern_slots;
      }
      if (limit == 0)
        limit = 1;
      /* Past the last pattern the strip goes on with pattern 0. */
      if (column >= (page + 1) * MUSIC_BEATS && column >= limit * MUSIC_BEATS) {
        beat = wrapBeat;
        column = i + beat;
      }
      int bits = scene->beatMasks[track][column];
      int o;
      if (bits) {
        o = idx * sizeof(MusicWidget);
        mark = &scene->beatMarks[idx];
        SetSpriteAnimationIndex(mark->image, (s16)(bits + target_021fef9c[track]));
        SetControlVisibility(mark, 1);
      } else {
        o = idx * sizeof(MusicWidget);
        mark = &scene->beatMarks[idx];
        SetControlVisibility(mark, 0);
      }
      /* beatMarks[idx].x and .y through the byte offset `o`; the member
       * form compiles differently. */
      *(s16 *)((u8 *)scene + o + 0x13218) = (s16)columnX;
      *(s16 *)((u8 *)scene + o + 0x1321a) = track * 20 + 70;
      mark->priority = 1;
      for (int b = 0; b < MUSIC_STEPS_PER_BEAT; b++) {
        if (bits & (1 << b)) {
          int step = column * MUSIC_STEPS_PER_BEAT + b;
          if (step == scene->timing.step && marks.x[track] == -1)
          {
            int t = ScrollArrangementBeatStrip_data_021fefdc[b];
            marks.x[track] = t + columnX;
          }
        } else if (scene->gridFlags[0]) {
          int step = column * MUSIC_STEPS_PER_BEAT + b;
          if (step == scene->timing.step && scene->mode == ARRANGE_PLAYING)
            scene->gridFlags[3] = 1;
        }
      }
    }
  }
  int any = 0;
  for (int k = 0; k < MUSIC_TRACKS; k++) {
    if (((WidgetFlags *)&scene->widgetsCE94[k + NOTE_INDICATOR].flags)->bit3)
      any = 1;
  }
  for (int k = 0; k < MUSIC_TRACKS; k++)
    UpdateTrackNoteIndicator(scene, k, marks.x[k], any);
}
