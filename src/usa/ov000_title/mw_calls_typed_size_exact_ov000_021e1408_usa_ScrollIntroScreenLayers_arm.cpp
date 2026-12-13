/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollIntroScreenLayers ov000_021e1408_usa_ScrollIntroScreenLayers
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
#define FillTilemapRange target_02008e20
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned char u8;
extern "C" {
void CopyTilemapRectangle(BgLayer *, int, int, int, int, TitleTilemap *, int, int);
void FillTilemapRange(BgLayer *, int);
}

/* The tilemap the opening scrolls through BG1 of both screens. */
#define SCROLL_TILEMAP 6
/* The two actors that move with the scroll. */
#define SCROLL_ACTOR_TOP 25
#define SCROLL_ACTOR_BOTTOM 26

/* Scrolls one opening scene across both screens' BG1: x from
 * (scroll9814 - scroll981C) >> 12 + 256 (at most 256), y from
 * scroll9818 >> 12. The pixel part of y goes to the BG1 y scroll of both
 * screens; tilemap 6 is copied into sub BG1 from tile row y / 8 down and
 * its rows from 24 - y / 8 on into main BG1 from the top, so it runs on
 * from one screen to the other; two actors follow at (x + 104, y - 99)
 * and (x + 104, y + 93). */
extern "C" void ScrollIntroScreenLayers(TitleScreen *title) {
  int x = ((title->scroll9814 - title->scroll981C) >> 12) + 256;
  if (x > 256)
    x = 256;
  int y = title->scroll9818 >> 12;
  int off = (-y) % 8 + 8;
  gScreens[SCREEN_MAIN].bgScroll[1][1] = off;
  int rows = y / 8;
  gScreens[SCREEN_SUB].bgScroll[1][1] = off;
  gScreens[SCREEN_MAIN].bgScroll[1][0] = -x;
  gScreens[SCREEN_SUB].bgScroll[1][0] = -x;
  BgLayer *layers = gBgLayers;
  FillTilemapRange(&gSubBg1, 0);
  FillTilemapRange(&gMainBg1, 0);
  int start = 24 - rows;
  int n = 38 - start;
  if (n >= 24)
    n = 24;
  if (rows >= 0) {
    CopyTilemapRectangle(&layers[5], 0, rows, 32, 26 - rows, &title->tilemaps[SCROLL_TILEMAP], 0, 0);
    CopyTilemapRectangle(&layers[1], 0, 0, 32, n, &title->tilemaps[SCROLL_TILEMAP], 0, start);
  } else {
    CopyTilemapRectangle(&layers[5], 0, 0, 32, 26, &title->tilemaps[SCROLL_TILEMAP], 0, -rows);
    CopyTilemapRectangle(&layers[1], 0, 0, 32, n, &title->tilemaps[SCROLL_TILEMAP], 0, start);
  }
  title->actors[SCROLL_ACTOR_TOP].x = x + 104;
  title->actors[SCROLL_ACTOR_TOP].y = y - 99;
  title->actors[SCROLL_ACTOR_BOTTOM].x = x + 104;
  title->actors[SCROLL_ACTOR_BOTTOM].y = y + 93;
}
