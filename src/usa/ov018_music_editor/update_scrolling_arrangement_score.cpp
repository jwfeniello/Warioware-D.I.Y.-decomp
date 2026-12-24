typedef unsigned char u8;
typedef short s16;
#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"

extern "C" {
int IsArrangementPlaying(ArrangementScene *);
int IsArrangementHighlighting(ArrangementScene *);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void UpdateTrackNoteIndicator(ArrangementScene *, int track, int x, int anyFlagged);
extern MusicSong *gMusicSong;
extern const s16 UpdateScrollingArrangementScore_data_021fefb0[]; /* start x of each track's play marker; -1 is none */
extern const s16 target_021fef9c[]; /* first beat mark animation per track */
extern const int UpdateScrollingArrangementScore_data_021fefbc[]; /* x offset of each step inside a beat mark */
}

/* The x scroll of the sub screen's BG3, which shows the strip. */
#define STRIP_SCROLL gScreens[SCREEN_SUB].bgScroll[3][0]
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

/* Draws the beat strip of the arrangement scene for shownTime once it has
 * caught up with the playback (UpdateArrangementPlayhead); while it moves,
 * ScrollArrangementBeatStrip does the same with an animation. The playhead
 * figures widgetsCE94[8]-[10] move until they reach x 128, from then on the
 * strip scrolls below them. Works out the current, previous and next pattern
 * (wrapping at pattern_count while playing, else at pattern_slots), stores
 * them with the scroll offset in barDrawArgs, and lays out 11 beat columns x
 * 5 tracks: each beat mark gets the animation for its step bits (beatMasks)
 * or is hidden. The step being played gives each track's play marker x
 * (UpdateTrackNoteIndicator); while gridFlags[0] is set and the song plays,
 * reaching a step without a note sets gridFlags[3]. */
extern "C" void UpdateScrollingArrangementScore(ArrangementScene *scene) {
  int pos = scene->shownTime;
  int beat;
  int page = pos / MUSIC_PATTERN_TIME;
  if (IsArrangementPlaying(scene)) {
    if (page >= (u8)gMusicSong->pattern_count) {
      page = 0;
      pos = 0;
    }
  } else if (page >= (u8)gMusicSong->pattern_slots) {
    page = 0;
    pos = 0;
  }
  int next = page + 1;
  if (IsArrangementPlaying(scene)) {
    if (next >= (u8)gMusicSong->pattern_count)
      next = 0;
  } else if (next >= (u8)gMusicSong->pattern_slots) {
    next = 0;
  }
  int prev = page - 1;
  if (IsArrangementPlaying(scene) || IsArrangementHighlighting(scene)) {
    if (prev < 0)
      prev = (u8)gMusicSong->pattern_count - 1;
    if (prev <= 0)
      prev = 0;
  } else {
    if (prev < 0)
      prev = (u8)gMusicSong->pattern_slots - 1;
  }

  int offset = (pos - page * MUSIC_PATTERN_TIME) * PATTERN_PIXELS / MUSIC_PATTERN_TIME;
  if (scene->widgetsCE94[8].x < 128) {
    int at = offset - STRIP_SCROLL;
    if (at > 128)
      at = 128;
    scene->widgetsCE94[8].x = at;
    scene->widgetsCE94[9].x = at;
    scene->widgetsCE94[10].x = at - 1;
  } else {
    STRIP_SCROLL = offset - 128;
  }

  int scroll = STRIP_SCROLL;
  scene->barDrawArgs[0] = page;
  scene->barDrawArgs[1] = prev;
  scene->barDrawArgs[2] = 0;
  scene->barDrawArgs[3] = next;
  scene->barDrawArgs[4] = 0;
  scene->barDrawArgs[5] = -scroll;

  /* x of the first visible column and the beat shown there */
  int x = 15 - STRIP_SCROLL;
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

  int idx, bits, wrapBeat, columnX;
  MusicWidget *mark;
  TrackMarks marks = *(const TrackMarks *)UpdateScrollingArrangementScore_data_021fefb0;
  for (int i = 0; i < MARK_COLUMNS; i++) {
    columnX = i * BEAT_PIXELS + x;
    wrapBeat = -i;
    for (int track = 0; track < MUSIC_TRACKS; track++) {
      idx = track * MARK_COLUMNS + i;
      int column = i + beat;
      int limit;
      if (IsArrangementPlaying(scene))
        limit = (u8)gMusicSong->pattern_count;
      else
        limit = (u8)gMusicSong->pattern_slots;
      if (limit == 0)
        limit = 1;
      /* Past the last pattern the strip goes on with pattern 0. */
      if (column >= (page + 1) * MUSIC_BEATS && column >= limit * MUSIC_BEATS) {
        beat = wrapBeat;
        column = i + beat;
      }
      bits = scene->beatMasks[track][column];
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
          if (step == scene->timing.step && marks.x[track] == -1) {
            int offset = UpdateScrollingArrangementScore_data_021fefbc[b];
            marks.x[track] = offset + columnX;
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
