/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAttributes main_02032c98_usa_SetSpriteAttributes
/* NAMES END */
struct SpriteAttributes {
  unsigned positionAndFlags;
  unsigned short tileAndPalette, pad;
};

extern "C" void SetSpriteAttributes(
    SpriteAttributes *out, unsigned x, unsigned y, unsigned priority,
    unsigned mode, unsigned mosaic, unsigned effect, unsigned shape,
    unsigned depth, unsigned tile, unsigned palette, unsigned transform) {
  if (effect == 0x100 || effect == 0x300) {
    if (mode == 3) {
      out->positionAndFlags =
          effect | ((shape | (((y & 255) | (transform << 25)) | (mode << 10) |
                              (mosaic << 12))) |
                    ((x & 511) << 16));
    } else {
      out->positionAndFlags =
          effect |
          ((shape | (((y & 255) | ((transform << 25) | (depth << 13))) |
                     (mode << 10) | (mosaic << 12))) |
           ((x & 511) << 16));
    }
  } else {
    if (mode == 3) {
      out->positionAndFlags =
          effect | ((shape | (((y & 255)) | (mode << 10) | (mosaic << 12))) |
                    ((x & 511) << 16));
    } else {
      out->positionAndFlags =
          effect | ((shape | (((y & 255) | (depth << 13)) | (mode << 10) |
                              (mosaic << 12))) |
                    ((x & 511) << 16));
    }
  }
  out->tileAndPalette = tile | (priority << 10) | (palette << 12);
}
