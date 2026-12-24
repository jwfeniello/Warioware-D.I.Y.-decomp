typedef unsigned char u8;
typedef short s16;
#include "wwdiy/music_editor.h"
#include "wwdiy/scene.h"

extern "C" {
void CopyTilemapRectangle(void *dst, int x, int y, int width, int height, void *src, int srcX, int srcY);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void UpdateTrackNoteIndicator(ArrangementScene *, int track, int x, int anyFlagged);
extern MusicSong *gMusicSong;
extern u8 gSubBg3[]; /* the strip's BG layer */
extern int gArrangementHighlightedSlot; /* the pattern shown */
extern const s16 UpdatePagedArrangementScore_data_021fef88[]; /* start x of each track's play marker; -1 is none */
extern const s16 target_021fef9c[]; /* first beat mark animation per track */
extern const int UpdatePagedArrangementScore_data_021fefcc[]; /* x offset of each step inside a beat mark */
}

/* The x scroll of the sub screen's BG3, which shows the strip. */
#define STRIP_SCROLL gScreens[SCREEN_SUB].bgScroll[3][0]
#define PATTERN_PIXELS 192 /* width of one pattern on the strip */
#define BEAT_PIXELS 24
#define MARK_COLUMNS 11    /* beat mark columns on screen */
#define NOTE_INDICATOR 11  /* widgetsCE94[11 + track] */

/* beatMarks[55]/[56]: the labels of the two patterns, [57]/[58] their numbers. */
#define PATTERN_LABEL 55
#define PATTERN_NUMBER 57
#define ANIMATION_LABEL_EVEN 0xe1
#define ANIMATION_LABEL_ODD 0xe2
#define ANIMATION_NUMBERS 0xb2 /* two per pattern */

/* Bit 3 of a widget's flags. */
struct WidgetFlags {
  u8 low : 3, bit3 : 1, high : 4;
};
/* Play marker position per track, -1 for none. */
struct TrackMarks {
  s16 x[MUSIC_TRACKS];
};

/* The beat strip in ARRANGE_HIGHLIGHTING (UpdateArrangementPlayhead): shows
 * the pattern gArrangementHighlightedSlot at x 32 and the start of the next
 * one, without scrolling. Copies their backgrounds from images[2] (even and
 * odd patterns have their own), places the playhead figures
 * widgetsCE94[8]-[10] for shownTime and the two patterns' labels and numbers,
 * then lays out the beat marks as UpdateScrollingArrangementScore does. */
extern "C" void UpdatePagedArrangementScore(ArrangementScene *scene) {
  int i;
  int beat;
  int page = gArrangementHighlightedSlot;
  int next;
  int column;
  int pos;
  void *tilemap = gSubBg3;
  next = page + 1;
  if (next >= (u8)gMusicSong->pattern_slots)
    next = 0;
  pos = scene->shownTime;
  if (page % 2 != 0)
    CopyTilemapRectangle(tilemap, 0, 6, 24, 15, &scene->images[2], 24, 6);
  else
    CopyTilemapRectangle(tilemap, 0, 6, 24, 15, &scene->images[2], 0, 6);
  if (next % 2 != 0)
    CopyTilemapRectangle(tilemap, 24, 6, 16, 15, &scene->images[2], 24, 6);
  else
    CopyTilemapRectangle(tilemap, 24, 6, 16, 15, &scene->images[2], 0, 6);

  STRIP_SCROLL = -32;
  int at = (pos - page * MUSIC_PATTERN_TIME) * PATTERN_PIXELS / MUSIC_PATTERN_TIME + 32;
  scene->widgetsCE94[8].x = at;
  scene->widgetsCE94[9].x = at;
  scene->widgetsCE94[10].x = at - 1;

  scene->beatMarks[PATTERN_LABEL].x = -STRIP_SCROLL;
  scene->beatMarks[PATTERN_NUMBER].x = 2 - STRIP_SCROLL;
  if (page % 2 != 0)
    SetSpriteAnimationIndex(scene->beatMarks[PATTERN_LABEL].image, ANIMATION_LABEL_ODD);
  else
    SetSpriteAnimationIndex(scene->beatMarks[PATTERN_LABEL].image, ANIMATION_LABEL_EVEN);
  SetSpriteAnimationIndex(scene->beatMarks[PATTERN_NUMBER].image, (s16)(page * 2 + ANIMATION_NUMBERS));
  scene->beatMarks[PATTERN_LABEL + 1].x = PATTERN_PIXELS - STRIP_SCROLL;
  scene->beatMarks[PATTERN_NUMBER + 1].x = PATTERN_PIXELS + 2 - STRIP_SCROLL;
  if (next % 2 != 0)
    SetSpriteAnimationIndex(scene->beatMarks[PATTERN_LABEL + 1].image, ANIMATION_LABEL_ODD);
  else
    SetSpriteAnimationIndex(scene->beatMarks[PATTERN_LABEL + 1].image, ANIMATION_LABEL_EVEN);
  SetSpriteAnimationIndex(scene->beatMarks[PATTERN_NUMBER + 1].image, (s16)(next * 2 + ANIMATION_NUMBERS));

  /* the beat shown in the first column, and its x */
  beat = gArrangementHighlightedSlot * MUSIC_BEATS;
  int x = 15 - STRIP_SCROLL;
  int idx, bits, wrapBeat, columnX;
  MusicWidget *mark;
  TrackMarks marks = *(const TrackMarks *)UpdatePagedArrangementScore_data_021fef88;
  for (i = 0; i < MARK_COLUMNS; i++) {
    columnX = i * BEAT_PIXELS + x;
    wrapBeat = -i;
    for (int track = 0; track < MUSIC_TRACKS; track++) {
      idx = track * MARK_COLUMNS + i;
      column = i + beat;
      int limit = (u8)gMusicSong->pattern_slots;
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
            int offset = UpdatePagedArrangementScore_data_021fefcc[b];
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
