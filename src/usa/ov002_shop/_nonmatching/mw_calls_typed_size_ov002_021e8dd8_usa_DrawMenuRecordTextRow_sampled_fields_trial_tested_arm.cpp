/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRankingLine ov002_021e8dd8_usa_DrawMenuRecordTextRow_v0
#define DrawOrientedText target_020175e4
#define gShopView target_020c0b64
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopView;
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
int _s32_div_f(int, int);
void DrawOrientedText(SceneTextCanvas *, int x, int y, int color, int flags, const u8 *);
}

#define MSG_NO_ENTRY 36 /* "--------" */
#define RANKING_LINE_PITCH 13
#define TEXT_COLOR 1
/* As MENU_TEXT_CENTERED, but x is the text's right edge. */
#define TEXT_RIGHT 0x222
#define SALES_DIGITS 4
/* A view entered as 5 + data_021a2be0 (see enum ShopView). */
#define SHOP_VIEW_5 5

/* Draws one line of the sales ranking (DrawRankingNames): the creation's
 * title and its maker, both centred in their columns, and the copies sold,
 * right-aligned without leading zeros. An empty rank shows "--------" for
 * both names. The ranking on the shop's home view (SHOP_VIEW_HOME) is a few
 * pixels further right and down. */
extern "C" void DrawRankingLine(ShopScene *, SceneTextCanvas *canvas, ShopRankEntry *entry,
                                int rank) {
    if (!canvas)
        return;
    int titleX, makerX, salesX, y;
    switch (gShopView) {
    case SHOP_VIEW_HOME:
        y = rank * RANKING_LINE_PITCH + 10;
        titleX = 50;
        makerX = 127;
        salesX = 182;
        break;
    case SHOP_VIEW_5:
    default:
        y = rank * RANKING_LINE_PITCH + 8;
        titleX = 46;
        makerX = 122;
        salesX = 178;
        break;
    }
    if (!entry || entry->index == -1) {
        u8 *none = GetMessageString(gMessageBank, MSG_NO_ENTRY);
        DrawOrientedText(canvas, titleX, y, TEXT_COLOR, MENU_TEXT_CENTERED, none);
        DrawOrientedText(canvas, makerX, y, TEXT_COLOR, MENU_TEXT_CENTERED, none);
    } else {
        /* The number becomes text through a 10-byte buffer, probably an
         * inlined routine. */
        u8 text[10];
        int digits[10];
        unsigned i;
        int number = *(volatile unsigned short *)&entry->value;
        u8 *dest = text;
        int leading = 1;
        u8 *end = text + 10;
        for (i = 0; i < SALES_DIGITS; i++) {
            int quotient = _s32_div_f(number, 10);
            digits[i] = number - quotient * 10;
            number = quotient;
        }
        for (i = 0; i < SALES_DIGITS && dest < end; i++) {
            int digit = digits[SALES_DIGITS - 1 - i];
            if (digit == 0 && leading && i != SALES_DIGITS - 1)
                continue;
            leading = 0;
            *dest++ = digit + '0';
        }
        if (dest >= end)
            dest = end - 1;
        while (dest < end)
            *dest++ = 0;
        DrawOrientedText(canvas, titleX, y, TEXT_COLOR, MENU_TEXT_CENTERED, entry->name);
        DrawOrientedText(canvas, makerX, y, TEXT_COLOR, MENU_TEXT_CENTERED, entry->info);
        DrawOrientedText(canvas, salesX, y, TEXT_COLOR, TEXT_RIGHT, text);
    }
}
