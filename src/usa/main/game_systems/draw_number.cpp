typedef unsigned short u16;

extern "C" void SetTilemapCell(void *map, int x, int y, int cell);

/* Writes a number into a tilemap with digits of 1 x 2 tiles, right to left from
 * (x, y): `digits` places, blank in front, with a minus sign when there is room
 * for it. */
extern "C" void DrawNumber(void *map, int x, int y, int value, int digits, int palette) {
    int neg;
    int i;
    neg = 0;
    if (value < 0) {
        value = -value;
        neg = 1;
    }
    int pal = palette << 12;
    u16 minusTop = pal | 0x1f;
    u16 minusBottom = pal | 0x3f;
    u16 blankTop = pal | 0x14;
    u16 blankBottom = pal | 0x34;
    for (i = 0; i < digits; x--, i++) {
        if (i >= 1 && value == 0) {
            if (neg) {
                SetTilemapCell(map, x, y, minusTop);
                SetTilemapCell(map, x, y + 1, minusBottom);
                neg = 0;
            } else {
                SetTilemapCell(map, x, y, blankTop);
                SetTilemapCell(map, x, y + 1, blankBottom);
            }
        } else {
            int d = value % 10;
            SetTilemapCell(map, x, y, (u16)(pal | (d + 0x15)));
            SetTilemapCell(map, x, y + 1, (u16)(pal | (d + 0x35)));
            value /= 10;
        }
    }
}
