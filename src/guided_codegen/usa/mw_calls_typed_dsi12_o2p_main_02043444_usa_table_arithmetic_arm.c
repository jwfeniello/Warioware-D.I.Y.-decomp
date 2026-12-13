/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTileRowsAndClearPadding main_02043444_usa_table_arithmetic
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void MemFill32(s32, void *, u32);
void MemCopy32(u32 *, s32, u32);

#define TILE_BYTES 0x20 /* a 4bpp tile */

/* One tile row of the tutorial balloon at `width` tiles, left speaker
 * (FillScenePanelCanvasRows; MirrorSpriteTiles is the mirrored version):
 * copies the balloon's right end tile (source + endSource) to
 * dest + endOffset and, when the balloon is wider than 3 tiles, the tile
 * before it to dest + beforeEndOffset; then clears the rest of the
 * 8-tile block after the end. `unused2` and `unused5` are not read. */
void CopyTileRowsAndClearPadding(s32 dest, s32 source, s32 unused2, s32 endOffset, s32 beforeEndOffset, u8 unused5, s32 endSource, u8 width) {
    s32 blockTiles;
    s32 end;

    if ((u32) width > 3U) {
        MemCopy32((u32 *)((source + endSource) - TILE_BYTES), dest + beforeEndOffset, TILE_BYTES);
    }
    end = dest + endOffset;
    MemCopy32((u32 *)(source + endSource), end, TILE_BYTES);
    blockTiles = width % 8;
    if (blockTiles <= 0) {
        return;
    }
    MemFill32(0, (void *)(end + TILE_BYTES), (8 - blockTiles) << 5);
}
