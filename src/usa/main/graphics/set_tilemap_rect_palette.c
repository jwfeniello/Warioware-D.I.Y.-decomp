#include "wwdiy/widget.h"

extern void SetTilemapCellPalette(Tilemap *map, unsigned int x, int y, int palette);

/* Sets the palette number of every cell of a width x height rectangle at
 * (left, top). */
void SetTilemapRectPalette(Tilemap *map, unsigned int left, int top, unsigned int width,
                           unsigned int height, int palette)
{
    int y;
    unsigned int x;

    for (y = top; (unsigned int)y < top + height; y++)
    {
        for (x = left; x < left + width; x++)
        {
            SetTilemapCellPalette(map, x, y, palette);
        }
    }
}
