#include "wwdiy/save.h"

int Get4bppTiledPixelAddress();
int FindUnusedGroupId();

/* The pixel (x, y) of 4-bit tile data, `widthTiles` tiles wide; the odd
 * pixels are in the high nibble. */
u8 GetTiledPixel4bpp(int pixels, int x, int y, int widthTiles) {
    if (x & 1) {
        return *(u8 *)Get4bppTiledPixelAddress(pixels, x, y, widthTiles) >> 4;
    }
    return *(u8 *)Get4bppTiledPixelAddress(pixels, x, y, widthTiles) & 0xF;
}

/* Looks for a free block on the card for a new creation of `kind` and keeps
 * it in SaveManager.freeId for the functions that write one. Returns whether
 * there is one. */
int FindFreeCreationBlock(SaveManager *manager, int kind) {
    int id;

    manager->writeKind = kind;
    id = FindUnusedGroupId(manager, kind);
    manager->freeId = id;
    if (id != -1) {
        return 1;
    }
    return 0;
}
