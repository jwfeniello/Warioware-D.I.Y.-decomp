/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawScoreBarBackgroundsAndNumbers ov018_021f5ba4_usa_global_method_raw
#define gScreens target_020c94f4
#define gSubBg3 target_021a0b5c
#define SetSpriteAnimationIndex target_0200aa2c
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
/* Background layer settings (docs/microgame_editor.md). */
extern u8 gScreens[];
void SetSpriteAnimationIndex(void *, short);
}

/* The tilemap drawn into. method_0200906c is CopyTilemapRectangle(tilemap,
 * x, y, width, height, source, sourceX, sourceY); the relocation names the
 * method, so the call stays a member call. */
struct Object_021a0b5c {
  void method_0200906c(int x, int y, int width, int height, void *source, int sourceX,
                       int sourceY);
};
extern "C" Object_021a0b5c gSubBg3;

#define ANIM_BAR_LABEL_EVEN 0xE1
#define ANIM_BAR_LABEL_ODD 0xE2
#define ANIM_PATTERN_NUMBER 0xB2 /* + 2 * pattern */
#define PATTERN_PIXELS 192       /* width of one pattern on the strip */

/* Indexing the widget first and taking its image inside the helper is
 * needed to match; beatMarks[i].image in place compiles differently. */
static inline void SetWidgetAnimation(MusicWidget *widget, short animation) {
  SetSpriteAnimationIndex(widget->image, animation);
}

/* A pattern number label: which pattern, and its x on the strip. */
struct BarLabel {
  int pattern;
  int x;
};

/* Draws the pattern backgrounds and numbers of the scrolling strip; the
 * arguments are ArrangementScene.barDrawArgs. `current`, `previous`,
 * `next` and `afterNext` are pattern indexes, `zero` is 0 from both
 * writers of barDrawArgs. The parity of each picks one of two background
 * tile variants (source x 24 for odd, 0 for even, 8 more for the narrow
 * piece), copied from images[2] into the tilemap gSubBg3 unless
 * the byte gScreens[0x258] is set. `x` is the strip's scroll
 * offset in pixels; it picks which patterns are on screen. Then places
 * the two visible pattern labels (beatMarks[55], [56]: animation 0xE1 /
 * 0xE2 by parity) and their numbers (beatMarks[57], [58]: animation
 * 0xB2 + 2 * pattern). */
extern "C" void DrawScoreBarBackgroundsAndNumbers(ArrangementScene *scene, int current,
                                                  int previous, int zero, int next,
                                                  int afterNext, int x) {
  BarLabel labels[2];
  Object_021a0b5c *tilemap = &gSubBg3;
  if (gScreens[0x258] == 0) {
    if (current % 2 != 0)
      tilemap->method_0200906c(0, 6, 0x18, 0xf, scene->images[2].head, 0x18, 6);
    else
      tilemap->method_0200906c(0, 6, 0x18, 0xf, scene->images[2].head, 0, 6);
    if (x < 0x20) {
      if (next % 2 != 0)
        tilemap->method_0200906c(0x18, 6, 0x18, 0xf, scene->images[2].head, 0x18, 6);
      else
        tilemap->method_0200906c(0x18, 6, 0x18, 0xf, scene->images[2].head, 0, 6);
      if (afterNext % 2 != 0)
        tilemap->method_0200906c(0x30, 6, 0x10, 0xf, scene->images[2].head, 0x18, 6);
      else
        tilemap->method_0200906c(0x30, 6, 0x10, 0xf, scene->images[2].head, 0, 6);
    } else if (x > 0x40) {
      if (zero % 2 != 0)
        tilemap->method_0200906c(0x18, 6, 0x10, 0xf, scene->images[2].head, 0x20, 6);
      else
        tilemap->method_0200906c(0x18, 6, 0x10, 0xf, scene->images[2].head, 8, 6);
      if (previous % 2 != 0)
        tilemap->method_0200906c(0x28, 6, 0x18, 0xf, scene->images[2].head, 0x18, 6);
      else
        tilemap->method_0200906c(0x28, 6, 0x18, 0xf, scene->images[2].head, 0, 6);
    } else {
      if (next % 2 != 0)
        tilemap->method_0200906c(0x18, 6, 0x10, 0xf, scene->images[2].head, 0x18, 6);
      else
        tilemap->method_0200906c(0x18, 6, 0x10, 0xf, scene->images[2].head, 0, 6);
      if (previous % 2 != 0)
        tilemap->method_0200906c(0x28, 6, 0x18, 0xf, scene->images[2].head, 0x18, 6);
      else
        tilemap->method_0200906c(0x28, 6, 0x18, 0xf, scene->images[2].head, 0, 6);
    }
  }
  if (x < -0xc) {
    labels[0].pattern = next;
    labels[0].x = x + PATTERN_PIXELS;
    labels[1].pattern = afterNext;
    labels[1].x = x + 2 * PATTERN_PIXELS;
  } else if (x > 0xb4) {
    labels[0].pattern = current;
    labels[0].x = x;
    labels[1].pattern = previous;
    labels[1].x = x - PATTERN_PIXELS;
  } else {
    labels[0].pattern = current;
    labels[0].x = x;
    labels[1].pattern = next;
    labels[1].x = x + PATTERN_PIXELS;
  }
  int i = 0;
  do {
    int labelX = labels[i].x;
    scene->beatMarks[i + 55].x = labelX;
    scene->beatMarks[i + 57].x = labelX + 2;
    int pattern = labels[i].pattern;
    if (pattern % 2 != 0)
      SetWidgetAnimation(&scene->beatMarks[i + 55], ANIM_BAR_LABEL_ODD);
    else
      SetWidgetAnimation(&scene->beatMarks[i + 55], ANIM_BAR_LABEL_EVEN);
    SetWidgetAnimation(&scene->beatMarks[i + 57],
                            (short)(pattern * 2 + ANIM_PATTERN_NUMBER));
    i++;
  } while (i < 2);
}
