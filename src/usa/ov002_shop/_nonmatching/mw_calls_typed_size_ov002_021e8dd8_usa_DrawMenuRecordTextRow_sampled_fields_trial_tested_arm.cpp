/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRankingLine ov002_021e8dd8_usa_DrawMenuRecordTextRow_v0
#define DrawOrientedText target_020175e4
#define gShopView target_020c0b64
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int gShopView;
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
int _s32_div_f(int, int);
void DrawOrientedText(u8 *, int, int, int, int, const u8 *);
}

extern "C" void DrawRankingLine(void *, u8 *layer, u8 *entry, int row) {
    if (!layer)
        return;
    int x1, x2, x3, y;
    switch (gShopView) {
    case 0:
        y = row * 13 + 10;
        x1 = 50;
        x2 = 127;
        x3 = 182;
        break;
    case 5:
    default:
        y = row * 13 + 8;
        x1 = 46;
        x2 = 122;
        x3 = 178;
        break;
    }
    if (!entry || (signed char)entry[1] == -1) {
        u8 *text = GetMessageString(gMessageBank, 36);
        DrawOrientedText(layer, x1, y, 1, 0x212, text);
        DrawOrientedText(layer, x2, y, 1, 0x212, text);
    } else {
        u8 buf[10];
        int digits[10];
        unsigned i;
        int number = *(volatile unsigned short *)(entry + 2);
        u8 *dest = buf;
        int leading = 1;
        u8 *end = buf + 10;
        for (i = 0; i < 4; i++) {
            int q = _s32_div_f(number, 10);
            digits[i] = number - q * 10;
            number = q;
        }
        for (i = 0; i < 4 && dest < end; i++) {
            int digit = digits[3 - i];
            if (digit == 0 && leading && i != 3)
                continue;
            leading = 0;
            *dest++ = digit + 48;
        }
        if (dest >= end)
            dest = end - 1;
        while (dest < end)
            *dest++ = 0;
        DrawOrientedText(layer, x1, y, 1, 0x212, entry + 4);
        DrawOrientedText(layer, x2, y, 1, 0x212, entry + 29);
        DrawOrientedText(layer, x3, y, 1, 0x222, buf);
    }
}
