/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBoardHeading ov005_021fb9c4_usa_cache_types
#define CopyTilemapRectangle target_0200906c
/* NAMES END */
#include "wwdiy/center_exchange.h"
#define gBoardBg target_021a0b0c       /* gBgLayers[3] */
/* The row of CenterTitle.NSCR for each CenterScene.heading, 0xFF none. */
#define gCenterHeadingRows target_022039cc
#define HEADINGS 0xC
#define HEADING_NONE 0xFF
extern unsigned char gCenterHeadingRows;
void CopyTilemapRectangle(void *target, int x, int y, unsigned int width, unsigned int height, void *source,
                          int sourceX, int sourceY);

/* Draws the heading of the page on the board: 22 x 3 tiles of the headings'
 * picture. */
void DrawBoardHeading(CenterScene *scene) {
    int sourceY;
    int sourceX;
    void *source;
    unsigned int height;
    union { unsigned char value; unsigned char bytes[HEADINGS]; } rows;
    unsigned int left;
    unsigned char *to;
    unsigned char *from;
    unsigned char byte;
    unsigned char row;

    from = &gCenterHeadingRows;
    to = &rows.value;
    left = HEADINGS;
    do {
        byte = *from;
        left -= 1;
        from += 1;
        *to = byte;
        to += 1;
    } while (left != 0);
    row = (&rows.value)[scene->heading];
    if (row != HEADING_NONE) {
        height = 3;
        source = &scene->titleScreen;
        sourceX = 5;
        sourceY = row * 3;
        CopyTilemapRectangle(&gBoardBg, 5, 4, 0x16U, height, source, sourceX, sourceY);
    }
}
