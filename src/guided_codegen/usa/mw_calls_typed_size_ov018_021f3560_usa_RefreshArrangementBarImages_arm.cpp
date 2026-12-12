/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarImages ov018_021f3560_usa_RefreshArrangementBarImages
#define gMusicSong target_021a2c1c
#define DrawGlyphToImageBuffer target_02039a64
#define SetSpriteAnimationIndex target_0200aa2c
#define SelectSoundPanelLayout target_021f75bc
#define GetArrangementBarX target_021f44b0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
/* One 368-byte widget of the editor's array at 0xe66c. */
struct W {
  u8 pre[200];
  u8 image[168]; /* sprite drawn by DrawGlyphToImageBuffer */
};
extern "C" {
extern MusicSong *gMusicSong;
short GetArrangementBarX(u8 *, int);
void SetSpriteAnimationIndex(void *, short),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, int, int), SelectSoundPanelLayout(u8 *, int);
int DrawGlyphToImageBuffer(u8 *, MusicPattern *, void *, int);
}
extern "C" const short target_0220b5de[]; /* per widget id, stride 32 shorts; [0] = x */

/* Editor fields by offset. */
#define ARRANGEMENT_MODE (*(int *)(editor + 0x1c5cc))

/* Redraws the image of every arrangement bar (widgets 25.. of the array at
 * 0xe66c) from its pattern, falling back to animation 0x14f when drawing
 * fails. Then moves the end marker after the last pattern in use and picks
 * the panel layout (0 when the song has no patterns), except in mode 1. */
extern "C" void RefreshArrangementBarImages(u8 *editor) {
  for (int slot = (u8)gMusicSong->pattern_slots - 1; slot >= 0; --slot) {
    W *bar = &((W *)(editor + 0xe66c))[slot + 25];
    SetSpriteAnimationIndex(bar->image, (short)(slot + 0x153));
    if (!DrawGlyphToImageBuffer(editor, &gMusicSong->patterns[slot], bar->image, 1))
      SetSpriteAnimationIndex(bar->image, 0x14f);
  }
  /* The (u8) casts match retail, which reads these song bytes unsigned. */
  int count = (u8)gMusicSong->pattern_count;
  if (count) {
    short x = target_0220b5de[(count + 24) * 32] + 8; /* x of the last bar used */
    short y = GetArrangementBarX(editor, count - 1);
    MoveWidgetToAbsolutePositionAlt(editor + 0x108ec, x, y - 9, 0, 4);
    if (ARRANGEMENT_MODE != 1)
      SelectSoundPanelLayout(editor, 1);
  } else if (ARRANGEMENT_MODE != 1)
    SelectSoundPanelLayout(editor, 0);
}
