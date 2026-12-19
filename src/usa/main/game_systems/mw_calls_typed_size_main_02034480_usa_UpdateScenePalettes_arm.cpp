/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameDisplayPalettes main_02034480_usa_UpdateScenePalettes
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteResourceAt target_02007a24
#define LightenPaletteColors target_02007c60
#define LoadPaletteData target_02007a08
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/microgame_play.h"
extern "C" {
// GetPaletteIndexForTarget turns VRAM target flags into a gPalettes index.
int GetPaletteIndexForTarget(int);
// (palette, byte offset, palette resource)
void LoadPaletteResourceAt(PaletteBuffer *, int, u8 *),
    // (palette, first colour, count, source palette resource, amount)
    LightenPaletteColors(PaletteBuffer *, int, int, u8 *, int),
    // (palette, byte offset, source colours, source byte offset, bytes)
    LoadPaletteData(PaletteBuffer *, int, void *, int, int);
}

#define PALETTE_ROW_COLORS 16
#define PALETTE_ROW_BYTES 32

// Loads the display's palette rows (the background's BG row and the
// sprites' OBJ row) into the main screen's palettes: the negative palette
// while frozen, the flash's lightened colours while it runs, else the
// normal palette.
extern "C" void LoadMicrogameDisplayPalettes(MicrogameDisplay *display) {
  if (display->frozen) {
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)],
                          display->bgPalette * PALETTE_ROW_BYTES, display->negativePalette);
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)],
                          display->objPalette * PALETTE_ROW_BYTES, display->negativePalette);
  } else if (display->flashTime) {
    int amount = (display->flashTime / 4096) * 4 - 32;
    if (amount < 0)
      amount = -amount;
    PaletteBuffer *bg = gPalettes + GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG);
    int obj = GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ);
    LightenPaletteColors(bg, display->bgPalette * PALETTE_ROW_COLORS, PALETTE_ROW_COLORS,
                         display->normalPalette, amount);
    LoadPaletteData(gPalettes + obj, display->objPalette * PALETTE_ROW_BYTES,
                    bg->colors, display->bgPalette * PALETTE_ROW_BYTES, PALETTE_ROW_BYTES);
  } else {
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)],
                          display->bgPalette * PALETTE_ROW_BYTES, display->normalPalette);
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)],
                          display->objPalette * PALETTE_ROW_BYTES, display->normalPalette);
  }
}
