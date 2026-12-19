/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCaseSprite234 main_02042b6c_usa_context
#define SetCaseBackDigit main_02042bf4_usa_context
#define SetCaseDateSprite main_02042b98_usa_context
#define GetCaseChartValue main_02042d84_usa_context
#define PlaceCaseSprite234 target_02042520
#define PlaceCaseDateSprite target_02042568
#define PlaceCaseBackDigit target_02042604
#define GetSlotWeeklySales target_0202a5a0
#define GetBuiltinWeeklySales target_0202a5c0
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

void PlaceCaseSprite234();
void PlaceCaseDateSprite();
void PlaceCaseBackDigit();
extern int GetSlotWeeklySales();
extern int GetBuiltinWeeklySales();

/* A sprite array of the case by its first element's field; the elements are
 * addressed as the case plus i * 4, as in the retail code. */
#define CASE_SPRITE(box, array, i) (((CreationCase *)((box) + ((i) * 4)))->array[0])

/* Gives the case sprite `i` of sprites234 (null to take it away) and places
 * it. */
void SetCaseSprite234(int box, int i, int sprite) {
    if (i < 0) {
        return;
    }
    if (i >= CASE_SPRITES_234) {
        return;
    }
    CASE_SPRITE(box, sprites234, i) = (MenuSprite *)sprite;
    if (sprite == 0) {
        return;
    }
    PlaceCaseSprite234(box, i, sprite);
}

/* Gives the case digit `i` of the date on its back (null to take it away)
 * and places it. */
void SetCaseBackDigit(int box, int i, int sprite) {
    if (i < 0) {
        return;
    }
    if (i >= CASE_BACK_SPRITES) {
        return;
    }
    CASE_SPRITE(box, caseBackDateDigits, i) = (MenuSprite *)sprite;
    if (sprite == 0) {
        return;
    }
    PlaceCaseBackDigit(box, i, sprite);
}

/* Gives the case digit `i` of the date on the package (null to take it
 * away) and places it. */
void SetCaseDateSprite(int box, int i, int sprite) {
    if (i < 0) {
        return;
    }
    if (i >= CASE_DATE_SPRITES) {
        return;
    }
    CASE_SPRITE(box, caseDateDigits, i) = (MenuSprite *)sprite;
    if (sprite == 0) {
        return;
    }
    PlaceCaseDateSprite(box, i, sprite);
}

/* Bar `week` of the sales chart on the back of the case: from the save
 * record's tables (source 0 and 1) or from the creation's own header
 * (source 2, CreationHeader.weeklySales). */
unsigned int GetCaseChartValue(CreationCase *box, int header, int record, int source, int slot, int week) {
    unsigned short sales;

    sales = 0;
    switch (source) {
    default:
        return 0U;
    case 0:
        if (record == 0) {
            return 0U;
        }
        return (unsigned int)GetSlotWeeklySales(record, box->kind, slot, week);
    case 1:
        if (record == 0) {
            return 0U;
        }
        return (unsigned int)GetBuiltinWeeklySales(record, box->kind, slot, week);
    case 2:
        if (header != 0) {
            sales = ((CreationHeader *)(header + (week * 2)))->weeklySales[0];
        }
        return (unsigned int)sales;
    }
}
