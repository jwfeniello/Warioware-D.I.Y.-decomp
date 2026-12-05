typedef unsigned short u16;

extern "C" void target_020094f0(void *, int, int, u16);

extern "C" void main_02037ad4_usa_DrawNumberAlt(void *map, int x, int y, int value, int digits, int palette) {
    int i;
    int pal = palette << 12;
    u16 blankTop = pal | 0x54;
    u16 blankBottom = pal | 0x74;
    for (i = 0; i < digits; x--, i++) {
        if (i >= 1 && value == 0) {
            target_020094f0(map, x, y, blankTop);
            target_020094f0(map, x, y + 1, blankBottom);
        } else {
            int d = value % 10;
            target_020094f0(map, x, y, (u16)(pal | (d + 0x55)));
            target_020094f0(map, x, y + 1, (u16)(pal | (d + 0x75)));
            value /= 10;
        }
    }
}
