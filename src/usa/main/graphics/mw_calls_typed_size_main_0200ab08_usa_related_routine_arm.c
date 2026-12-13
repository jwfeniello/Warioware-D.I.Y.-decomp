/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteImagePalette main_0200ab08_usa_related_routine
#define NNS_G2dMakeCellToOams target_02089b5c
#define GetSpriteFrameEntry target_020883f8
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;

int NNS_G2dMakeCellToOams(int *, int, const void *, int *, int *, int, u32);
const void *GetSpriteFrameEntry(const void *, u32);

/* Returns the OBJ palette number of the image's first OAM entry: the
 * palette of the current cell's first entry plus the image's palette
 * adjustment (bits 12-15 of each). 0 when the cell gives no entries. */
u32 GetSpriteImagePalette(SpriteImage *image) {
    /* The OAM buffer, as words: attributes 0 and 1, then 2. */
    struct {
        int attributes01;
        u32 attributes2; unsigned char rest[SPRITE_MAX_OAM * 8 - 8];
    } entries;
    u32 doubleSize;
    int affineIndex;
    int *position;
    const void *cell;

    if (image->animations != 0) {
        cell = image->currentCell;
    } else {
        cell = GetSpriteFrameEntry(image->cells, (u32) (unsigned short) image->cell);
    }
    position = &image->x;
    affineIndex = 0;
    doubleSize = 1;
    if (NNS_G2dMakeCellToOams(&entries.attributes01, SPRITE_MAX_OAM, cell, 0, position, affineIndex, doubleSize) == 0) {
        return 0U;
    }
    return ((entries.attributes2 << 16) >> 28) + ((((u32) image->attributes) << 16) >> 28);
}
