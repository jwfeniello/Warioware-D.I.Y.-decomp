/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollIntroBackgroundRows ov000_021e1948_usa_ScrollIntroBackgroundRows
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned char u8;
extern "C" {
void CopyTilemapRectangle(BgLayer *, int, int, int, int, TitleTilemap *, int, int);
}

/* The title's two rising tilemaps: 36 on main BG1, 37 on main BG0. */
#define RISE_TILEMAP_BG1 36
#define RISE_TILEMAP_BG0 37
#define RISE_FILL_ROW 25               /* the source row that fills below */

/* Raises the title's background on main BG0 and BG1 by rowScroll >> 12
 * pixels: the pixel part goes to both layers' y scroll, the top
 * rows + 1 tile rows of tilemaps 37 (BG0) and 36 (BG1), taken from row
 * 24 - rows on, go to the top, and the rows below are filled with row 25
 * of each. */
extern "C" void ScrollIntroBackgroundRows(TitleScreen *title) {
  BgLayer *banks = gBgLayers;
  int scroll = title->rowScroll >> 12;
  int rows = scroll / 8;
  int pos = (-scroll) % 8 + 8;
  gScreens[SCREEN_MAIN].bgScroll[0][1] = pos;
  gScreens[SCREEN_MAIN].bgScroll[1][1] = pos;
  CopyTilemapRectangle(&gMainBg1, 0, 0, 32, rows + 1, &title->tilemaps[RISE_TILEMAP_BG1], 0,
                  24 - rows);
  CopyTilemapRectangle(banks, 0, 0, 32, rows + 1, &title->tilemaps[RISE_TILEMAP_BG0], 0, 24 - rows);
  for (unsigned i = rows + 1; i < 25; ++i) {
    CopyTilemapRectangle(&banks[1], 0, i, 32, 1, &title->tilemaps[RISE_TILEMAP_BG1], 0, RISE_FILL_ROW);
    CopyTilemapRectangle(banks, 0, i, 32, 1, &title->tilemaps[RISE_TILEMAP_BG0], 0, RISE_FILL_ROW);
  }
}
