typedef unsigned short u16;

extern "C" void target_020094f0(void *, int, int, u16);

extern "C" void main_02037970_usa_DrawNumber(void *map, int x, int y, int value, int digits, int palette) {
    int pal = palette << 12;
    u16 minusTop = pal | 0x1f;
    u16 blankTop = pal | 0x14;
    u16 minusBottom = pal | 0x3f;
    u16 blankBottom = pal | 0x34;
    int neg = 0;
    if (value < 0) {
        value = -value;
        neg = 1;
    }
    for (int i = 0; i < digits; i++, x--) {
        if (i >= 1 && value == 0) {
            if (neg) {
                target_020094f0(map, x, y, minusTop);
                target_020094f0(map, x, y + 1, minusBottom);
                neg = 0;
            } else {
                target_020094f0(map, x, y, blankTop);
                target_020094f0(map, x, y + 1, blankBottom);
            }
        } else {
            int d = value % 10;
            target_020094f0(map, x, y, (u16)(pal | (d + 0x15)));
            target_020094f0(map, x, y + 1, (u16)(pal | (d + 0x35)));
            value /= 10;
        }
    }
}
