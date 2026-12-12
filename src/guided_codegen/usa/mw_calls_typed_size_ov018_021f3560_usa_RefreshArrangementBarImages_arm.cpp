/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarImages ov018_021f3560_usa_RefreshArrangementBarImages
#define gMusicSong target_021a2c1c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetArrangementButtonsEnabled target_021f75bc
#define DrawGlyphToImageBuffer target_02039a64
#define GetArrangementBarY target_021f44b0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gArrangementLayoutX target_0220b5de
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
short GetArrangementBarY(ArrangementScene *, int);
void SetSpriteAnimationIndex(u8 *, short),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, int, int),
    SetArrangementButtonsEnabled(ArrangementScene *, int);
int DrawGlyphToImageBuffer(ArrangementScene *, MusicPattern *, u8 *, int);
}
extern "C" const short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */

#define ANIM_BAR 0x153       /* + slot */
#define ANIM_BAR_BLANK 0x14F /* when the pattern image cannot be drawn */

/* Redraws the image of every slot bar from its pattern
 * (DrawGlyphToImageBuffer, after setting animation 0x153 + slot), falling
 * back to animation 0x14F when drawing fails. Then, if the song has
 * patterns, moves the end marker after the bar of the last one; outside
 * ARRANGE_PLAYING it also picks the panel layout (1, or 0 when
 * pattern_count is 0). */
extern "C" void RefreshArrangementBarImages(ArrangementScene *scene) {
  for (int slot = (u8)gMusicSong->pattern_slots - 1; slot >= 0; --slot) {
    MusicWidget *bar = &scene->widgets[slot + ARRANGE_SLOT_WIDGETS];
    SetSpriteAnimationIndex(bar->image, (short)(slot + ANIM_BAR));
    if (!DrawGlyphToImageBuffer(scene, &gMusicSong->patterns[slot], bar->image, 1))
      SetSpriteAnimationIndex(bar->image, ANIM_BAR_BLANK);
  }
  /* The (u8) casts match retail, which reads these song bytes unsigned. */
  int count = (u8)gMusicSong->pattern_count;
  if (count) {
    /* x of the bar of slot count - 1 */
    short x = gArrangementLayoutX[(count + ARRANGE_SLOT_WIDGETS - 1) * ARRANGE_LAYOUT_SHORTS] + 8;
    short y = GetArrangementBarY(scene, count - 1); /* the bar's y */
    MoveWidgetToAbsolutePositionAlt(&scene->widgets[ARRANGE_END_MARKER], x, y - 9, 0, 4);
    if (scene->mode != ARRANGE_PLAYING)
      SetArrangementButtonsEnabled(scene, 1);
  } else if (scene->mode != ARRANGE_PLAYING)
    SetArrangementButtonsEnabled(scene, 0);
}
