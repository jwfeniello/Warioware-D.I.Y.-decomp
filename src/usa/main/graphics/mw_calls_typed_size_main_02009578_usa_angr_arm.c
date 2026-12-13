/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapRectPalette main_02009578_usa_angr
#define SetTilemapCellPalette target_0200952c
/* NAMES END */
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
