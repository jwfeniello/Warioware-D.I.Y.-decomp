typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/scene.h"

extern "C" void MIi_CpuCopyFast(const void *from, void *to, u32 size);

#define BALLOON_HEIGHT 32
#define TILE_SIZE 8 /* pixels */
#define PIXEL_BITS 4
#define SCROLL_ROWS 2
#define BACKGROUND_COLOR 14

#pragma always_inline on
static inline int BytesOf(int bits) { return bits / 8; }
static inline int AtMostTile(int pixels) { return pixels > TILE_SIZE ? TILE_SIZE : pixels; }

/* The bits of a pixel row left and right of the pixels to change. */
#define KEEP_MASK(leftBits, rightBits) (~((u32)-1 >> (leftBits) << ((rightBits) + (leftBits)) >> (rightBits)))

/* Scrolls the text of the tutorial balloon up by 2 pixels, in pixel columns
 * x to x + width, and fills in at the bottom with colour 14, the balloon's
 * background. The canvas is four rows of OBJ tiles, laid out as 8 x 4-tile
 * sprites and a 4 x 4 one, so the tile below is `stride` tiles on; columns
 * that do not fill a tile go through a pixel mask. Those move by one row only
 * (but for the last two), so the edges of the text lag behind its middle. */
extern "C" void ScrollBalloonTextRows(SceneCharCanvas *canvas, int x, int width) {
    if (!canvas)
        return;

    int end = x + width;
    unsigned long rowBytes = BytesOf(canvas->colorBits * TILE_SIZE);
    int tileBytes = rowBytes * TILE_SIZE;
    int lastColumn = (end + 7) & ~7;
    u8 *pixels = canvas->characters;
    u32 fill = BACKGROUND_COLOR | BACKGROUND_COLOR << 4;
    fill |= fill << 8;
    fill |= fill << 16;
    int tileRow;
    int firstColumn;
    firstColumn = x & ~7;

    for (int row = 0; row < BALLOON_HEIGHT; row += TILE_SIZE) {
        /* Pixel rows 4 to 27 of the balloon hold text. */
        int top;
        if (row < 4)
            top = 4 - row;
        else
            top = 0;
        long height = AtMostTile(28 - row);
        height -= top;

        int column = firstColumn;
        if (firstColumn < lastColumn) {
            tileRow = row / TILE_SIZE;
            for (; column < lastColumn; column += TILE_SIZE) {
                int tileX = column / TILE_SIZE;
                int sprite = tileX / 8;
                int xInSprite = tileX - sprite * 8;
                int stride = sprite == 3 ? 4 : 8;
                int tile = xInSprite + (tileRow * stride + sprite * 32);
                int left = column < x ? x - column : 0;
                int count = end - column;
                if (count > TILE_SIZE)
                    count = TILE_SIZE;
                count -= left;
                u8 *data = pixels + tile * tileBytes;

                if (count == TILE_SIZE && height == TILE_SIZE && row + TILE_SIZE < BALLOON_HEIGHT) {
                    MIi_CpuCopyFast(data + rowBytes * SCROLL_ROWS, data, (height - SCROLL_ROWS) * rowBytes);
                    MIi_CpuCopyFast(data + stride * tileBytes, data + (height - SCROLL_ROWS) * rowBytes,
                                    rowBytes * SCROLL_ROWS);
                } else {
                    int leftBits = left * PIXEL_BITS;
                    int rightBits = 32 - (leftBits + count * PIXEL_BITS);
                    u32 keep = KEEP_MASK(leftBits, rightBits);
                    u32 mask = ~keep;
                    u32 *to = (u32 *)data + top;
                    u32 *stop = to + height;
                    if (row + TILE_SIZE < BALLOON_HEIGHT) {
                        while (to < stop - SCROLL_ROWS) {
                            /* One row down, although a full tile moves two.
                             * The masks are written out again: retail's
                             * registers need it. */
                            *to = (to[0] & KEEP_MASK(leftBits, rightBits)) | (to[1] & ~keep);
                            to++;
                        }
                        u32 *from = (u32 *)(data + stride * tileBytes);
                        while (to < stop) {
                            *to = (*to & keep) | (*from++ & mask);
                            to++;
                        }
                    } else {
                        u32 color = fill & mask;
                        while (to < stop) {
                            *to = color | (*to & keep);
                            to++;
                        }
                    }
                }
            }
        }
    }
}
