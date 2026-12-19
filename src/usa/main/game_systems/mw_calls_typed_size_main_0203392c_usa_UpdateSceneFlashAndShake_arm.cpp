/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneFlashAndShake main_0203392c_usa_UpdateSceneFlashAndShake
#define GetPaletteIndexForTarget target_02007eb0
#define LightenPaletteColors target_02007c60
#define LoadPaletteData target_02007a08
#define LoadMicrogameDisplayPalettes target_02034480
#define LoadPaletteResourceAt target_02007a24
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/microgame_play.h"
extern "C" {
// GetPaletteIndexForTarget turns VRAM target flags into a gPalettes index.
int GetPaletteIndexForTarget(int);
void LoadPaletteResourceAt(PaletteBuffer *, int, u8 *),
    // (palette, first colour, count, source palette resource, amount)
    LightenPaletteColors(PaletteBuffer *, int, int, u8 *, int),
    // (palette, byte offset, source colours, source byte offset, bytes)
    LoadPaletteData(PaletteBuffer *, int, void *, int, int);
void LoadMicrogameDisplayPalettes(MicrogameDisplay *);
}

#define PALETTE_ROW_COLORS 16
#define PALETTE_ROW_BYTES 32
// The shake shift flips every 0x4000 (4 ticks).
#define SHAKE_PERIOD 16384

// Display slot 8 (tick), every engine tick with the time passed. Runs the
// flash (effect 0): the BG palette row is lightened from the normal
// palette by |ticks left * 4 - 32| and copied to the OBJ palette row, and
// the palettes are reloaded when it ends. Runs the shake (effect 1): BG0
// and BG3 of the main screen move +-2 pixels on x and the sprites the
// other way, back to 0 when it ends. Nothing runs while frozen.
extern "C" void UpdateSceneFlashAndShake(MicrogameDisplay *display,
                                         int elapsed) {
  if (display->frozen)
    return;
  if (display->flashTime > 0) {
    display->flashTime -= elapsed;
    if (display->flashTime > 0) {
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
      display->flashTime = 0;
      LoadMicrogameDisplayPalettes(display);
    }
  }
  if (display->shakeTime > 0) {
    display->shakeTime -= elapsed;
    int shift = ((display->shakeTime / SHAKE_PERIOD) & 1) ? DISPLAY_SHAKE_PIXELS : -DISPLAY_SHAKE_PIXELS;
    gScreens[SCREEN_MAIN].bgScroll[3][0] = shift;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = shift;
    for (int i = 0; i < MICROGAME_OBJECTS; i++)
      DISPLAY_SHIFTED_SPRITE(DISPLAY_SHIFTED_BASE(display, i))->shakeX = -gScreens[SCREEN_MAIN].bgScroll[3][0];
    if (display->shakeTime <= 0) {
      display->shakeTime = 0;
      gScreens[SCREEN_MAIN].bgScroll[3][0] = 0;
      gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
      for (int i = 0; i < MICROGAME_OBJECTS; i++)
        DISPLAY_SHIFTED_SPRITE(DISPLAY_SHIFTED_BASE(display, i))->shakeX = 0;
    }
  }
}
