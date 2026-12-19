/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRankingDate ov002_021e8b3c_usa_m2c_abi_sweep_sp2p4_natural_s
#define GetDateTimeFields target_0200131c
#define DrawDateDigits target_021e8bb0
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
#include "wwdiy/shop.h"
#define NULL 0

s32 GetDateTimeFields();
void DrawDateDigits();

/* Draws the date of day number `date` (GetDateTimeFields) on the sales
 * ranking board with six digit sprites, placed at the x positions `digitX`
 * (gShopDayDigitX and its relatives). */
void DrawRankingDate(ShopScene *scene, u16 date, MenuSprite *digits, const s16 *digitX) {
    s32 year;
    s32 month;
    s32 day;
    s32 weekday;

    if ((digits != NULL) && (digitX != NULL)) {
        year = 0;
        weekday = 0;
        month = 1;
        day = 1;
        GetDateTimeFields(date, &year, &month, &day, &weekday);
        DrawDateDigits(scene, year, month, day, digits, digitX);
    }
}
