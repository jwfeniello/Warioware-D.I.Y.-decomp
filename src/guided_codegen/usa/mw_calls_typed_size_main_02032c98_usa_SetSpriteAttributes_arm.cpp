/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAttributes main_02032c98_usa_SetSpriteAttributes
/* NAMES END */
// One OAM entry: attr0 in the low half of the first word, attr1 in the high
// half, then attr2.
struct SpriteAttributes {
  unsigned positionAndFlags;
  unsigned short tileAndPalette, pad;
};

// OAM attr0 bits 8-9 (`effect`): rotation/scaling on, and double size.
#define OBJ_AFFINE 0x100
#define OBJ_AFFINE_DOUBLE 0x300
#define OBJ_MODE_BITMAP 3

// Packs an OAM entry: y (8 bits), mode (bits 10-11), mosaic (bit 12) and
// colour depth (bit 13) into attr0, x (9 bits) into attr1; `effect` and
// `shape` are already in place (`effect`: attr0 bits 8-9, or the attr1 flip
// bits << 16 as BuildObjectSpriteAttributes passes them; `shape`: attr0
// bits 14-15 and the attr1 size bits << 16). The affine parameter number (`transform`, attr1 bits
// 9-13) is only stored for an affine OBJ, and a bitmap OBJ (mode 3) has no
// depth bit. attr2 is tile | priority << 10 | palette << 12.
extern "C" void SetSpriteAttributes(
    SpriteAttributes *out, unsigned x, unsigned y, unsigned priority,
    unsigned mode, unsigned mosaic, unsigned effect, unsigned shape,
    unsigned depth, unsigned tile, unsigned palette, unsigned transform) {
  if (effect == OBJ_AFFINE || effect == OBJ_AFFINE_DOUBLE) {
    if (mode == OBJ_MODE_BITMAP) {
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
    if (mode == OBJ_MODE_BITMAP) {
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
