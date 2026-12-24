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

#pragma always_inline on
static inline void SplitNumber(unsigned *digits, unsigned count, unsigned number) {
  for (unsigned i = 0; i < count; i++) {
    int quotient = _s32_div_f(number, 10);
    digits[i] = number - quotient * 10;
    number = quotient;
  }
}
void CopyWideSpace(char *), CopyWideDigit(char *, unsigned digit);
static inline void FormatNumber(char *text, unsigned capacity, unsigned value, unsigned count, bool pad, bool ascii) {
  int leading;
  char *end;
  unsigned digits[10];
  if (count > 10) {
    text[0] = 0;
  } else {
    end = text + capacity;
    leading = 1;
    SplitNumber(digits, count, value);
    for (unsigned i = 0; i < count && text < end; i++) {
      unsigned digit = digits[count - 1 - i];
      if (digit || !leading || i == count - 1) {
        if (ascii)
          *text++ = '0' + digit;
        else {
          CopyWideDigit(text, digit);
          text += 3;
        }
        leading = 0;
      } else {
        if (pad) {
          CopyWideSpace(text);
          text += 3;
        }
      }
    }
    if (text >= end)
      text = end - 1;
    while (text < end)
      *text++ = 0;
  }
}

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
        char text[10];
        FormatNumber(text, sizeof(text), entry->value, SALES_DIGITS, false, true);
        DrawOrientedText(canvas, titleX, y, TEXT_COLOR, MENU_TEXT_CENTERED, entry->name);
        DrawOrientedText(canvas, makerX, y, TEXT_COLOR, MENU_TEXT_CENTERED, entry->info);
        DrawOrientedText(canvas, salesX, y, TEXT_COLOR, TEXT_RIGHT, (u8 *)text);
    }
}
