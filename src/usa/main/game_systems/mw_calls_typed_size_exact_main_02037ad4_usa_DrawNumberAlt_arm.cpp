/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNumberAlt main_02037ad4_usa_DrawNumberAlt
#define SetTilemapCell target_020094f0
/* NAMES END */
typedef unsigned short u16;

extern "C" void SetTilemapCell(void *, int, int, u16);

// The characters of the digits: digit d is two cells high, character
// DIGIT_TOP + d above DIGIT_BOTTOM + d; the character before each is
// blank.
#define DIGIT_TOP 0x55
#define DIGIT_BOTTOM 0x75

// Draws `value` as `digits` two-cell-high digits into a tilemap, the last
// digit at (x, y) and the others leftwards; leading zeros after the first
// digit are left blank. `palette` goes into bits 12-15 of each cell.
extern "C" void DrawNumberAlt(void *map, int x, int y, int value, int digits, int palette) {
    int i;
    int pal = palette << 12;
    u16 blankTop = pal | (DIGIT_TOP - 1);
    u16 blankBottom = pal | (DIGIT_BOTTOM - 1);
    for (i = 0; i < digits; x--, i++) {
        if (i >= 1 && value == 0) {
            SetTilemapCell(map, x, y, blankTop);
            SetTilemapCell(map, x, y + 1, blankBottom);
        } else {
            int d = value % 10;  // the lowest digit left
            SetTilemapCell(map, x, y, (u16)(pal | (d + DIGIT_TOP)));
            SetTilemapCell(map, x, y + 1, (u16)(pal | (d + DIGIT_BOTTOM)));
            value /= 10;
        }
    }
}
