/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Get4bppTiledPixelAddress main_0200811c_usa_refined
/* NAMES END */

/* Returns the address of the byte holding pixel (x, y) of a 4-bit tiled
 * image `widthTiles` tiles wide: 8x8 tiles of 32 bytes, 4 bytes a row,
 * two pixels a byte. Terms: tile row, then (pixel pair in the row, tile
 * column), then row in the tile; other groupings compile differently. */
int Get4bppTiledPixelAddress(int pixels, int x, int y, int widthTiles) {
    return pixels + ((((y >> 3) << 5) * widthTiles) + (((x & 7) >> 1) + ((x >> 3) << 5)) + ((y & 7) << 2));
}
