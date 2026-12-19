/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawComicTitlePage ov028_021df664_usa_SetRecordLabelsAndPalettes
#define LoadPaletteData target_02007a08
#define GetPaletteIndexForTarget target_02007eb0
#define BuildTextGlyphs target_020123a0
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/comic_player.h"
typedef unsigned char u8;
extern "C" {
int GetPaletteIndexForTarget(int);
void BuildTextGlyphs(ComicText *, int, int, int, int, int, int, int, int, u8 *, int,
                     u8 *, int, int, int),
    LoadPaletteData(PaletteBuffer *, int, u8 *, int, int);
}
/* The palettes that take the comic's colours: the BG palettes of both
 * engines, by VRAM target (GetPaletteIndexForTarget). */
#define SUB_BG_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
#define MAIN_BG_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)

/* Sets up the title page: draws the comic's title and subtitle (each cut
 * at its last byte) with the 16-pixel font at (128, 61) and (248, 147),
 * and loads the comic's colours into both BG palettes from the palette
 * file: its primary row into colours 96-127, then colours 14-31 of its
 * secondary row into 110-127. */
extern "C" void DrawComicTitlePage(ComicPlayer *scene) {
  int secondary;
  int primary;
  {
    u8 *comic = scene->comic;
    comic[COMIC_TITLE_END] = 0;
    BuildTextGlyphs(&scene->titleText, scene->sprites.cells, 0, 0, 4, 0, 48, 16, 16,
                    comic + COMIC_TITLE, 1, scene->font16, 12, 2, 1);
    scene->titleText.x = 128;
    scene->titleText.y = 61;
  }
  {
    u8 *comic = scene->comic;
    comic[COMIC_SUBTITLE_END] = 0;
    BuildTextGlyphs(&scene->subtitleText, scene->sprites.cells, 0, 12, 4, 0, 48, 16, 16,
                    comic + COMIC_SUBTITLE, 1, scene->font16, 12, 1, 1);
    scene->subtitleText.x = 248;
    scene->subtitleText.y = 147;
  }
  u8 *comic = scene->comic;
  primary = comic[COMIC_PALETTE_PRIMARY] * 32;
  secondary = comic[COMIC_PALETTE_SECONDARY] * 32;
  PaletteBuffer *subBank = gPalettes;
  int subIndex = GetPaletteIndexForTarget(SUB_BG_TARGET);
  PaletteBuffer *sub = subBank + subIndex;
  PaletteBuffer *mainBank = gPalettes;
  int mainIndex = GetPaletteIndexForTarget(MAIN_BG_TARGET);
  PaletteBuffer *main = mainBank + mainIndex;
  LoadPaletteData(sub, 96, scene->palette.colors, primary, 32);
  LoadPaletteData(sub, 110, scene->palette.colors, secondary + 14, 18);
  LoadPaletteData(main, 96, scene->palette.colors, primary, 32);
  LoadPaletteData(main, 110, scene->palette.colors, secondary + 14, 18);
}
