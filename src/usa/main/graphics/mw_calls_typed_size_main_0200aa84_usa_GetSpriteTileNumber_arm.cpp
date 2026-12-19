/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteTileNumber main_0200aa84_usa_GetSpriteTileNumber
#define NNS_G2dGetCellDataByIdx target_020883f8
#define NNS_G2dMakeCellToOams target_02089b5c
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" {
const void *NNS_G2dGetCellDataByIdx(const void *, unsigned short);
int NNS_G2dMakeCellToOams(SpriteOam *, int, const void *, void *, void *, int, int);
}
/* SpriteImage.attributes as a bit field, as the code reads it. */
struct TileBits {
  unsigned short tile : 10;
  unsigned short rest : 6;
};

/* Returns the OBJ tile number of the image's first OAM entry: the tile of
 * the current cell's first entry plus the image's tile adjustment. 0 when
 * the cell gives no entries. */
extern "C" int GetSpriteTileNumber(SpriteImage *image) {
  SpriteOam entries[SPRITE_MAX_OAM];
  const void *cell;
  if (image->animations)
    cell = image->currentCell;
  else
    cell = NNS_G2dGetCellDataByIdx(image->cells, image->cell);
  if (!NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, cell, 0, &image->x, 0, 1))
    return 0;
  return (entries[0].tile) + (((TileBits *)&image->attributes)->tile);
}
