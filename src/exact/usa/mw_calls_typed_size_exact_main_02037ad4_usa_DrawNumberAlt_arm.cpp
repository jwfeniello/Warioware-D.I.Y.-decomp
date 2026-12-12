/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawNumberAlt main_02037ad4_usa_DrawNumberAlt
#define SetTilemapCell target_020094f0
/* NAMES END */
typedef unsigned short u16;

extern "C" void SetTilemapCell(void *, int, int, u16);

extern "C" void DrawNumberAlt(void *map, int x, int y, int value, int digits, int palette) {
    int i;
    int pal = palette << 12;
    u16 blankTop = pal | 0x54;
    u16 blankBottom = pal | 0x74;
    for (i = 0; i < digits; x--, i++) {
        if (i >= 1 && value == 0) {
            SetTilemapCell(map, x, y, blankTop);
            SetTilemapCell(map, x, y + 1, blankBottom);
        } else {
            int d = value % 10;
            SetTilemapCell(map, x, y, (u16)(pal | (d + 0x55)));
            SetTilemapCell(map, x, y + 1, (u16)(pal | (d + 0x75)));
            value /= 10;
        }
    }
}
