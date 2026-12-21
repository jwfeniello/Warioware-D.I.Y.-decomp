#include "wwdiy/widget.h"

int NNS_G2dMakeCellToOams(SpriteOam *, int, int, int *, int *, int, unsigned int);
const void *NNS_G2dGetCellDataByIdx(const void *, unsigned int);  /* cell `n` of a cell bank */

/* The x coordinate of the first OAM entry of the cell the image shows, as the
 * hardware stores it (9 bits); 0 when the cell has no entry. */
unsigned int GetSpriteImageOamX(SpriteImage *image) {
    SpriteOam entries[SPRITE_MAX_OAM];
    unsigned int doubleSize;
    int affineIndex;
    int *position;
    const void *cell;

    if (image->animations != 0) {
        cell = image->currentCell;
    } else {
        cell = NNS_G2dGetCellDataByIdx(image->cells, *(unsigned short *)&image->cell);
    }
    position = &image->x;
    affineIndex = 0;
    doubleSize = 1;
    if (NNS_G2dMakeCellToOams(entries, SPRITE_MAX_OAM, (int)cell, 0, position, affineIndex, doubleSize) == 0) {
        return 0;
    }
    return entries[0].x;
}
