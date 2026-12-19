/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCaseDate main_020419f4_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define SetCaseKind main_020422a8_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define PlaceCaseLengthDigit main_020424a0_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetDateTimeFields target_0200131c
#define LoadCaseTilemap target_02040c48
#define ShowCaseLengthDigits target_02042388
#define PlaceCase target_020423c8
#define PlaceCaseTitle target_02042420
#define PlaceCaseAuthorLabel target_0204246c
#define PlaceCaseBrandLabel target_020424b8
#define PlaceCaseOriginLabel target_020424ec
#define PlaceCaseSprite234 target_02042520
#define PlaceCaseDateSprite target_02042568
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* The remainder of the runtime's division, its high word. */
#define SECOND_REG(value) ((unsigned int)((unsigned long long)(value) >> 32))
extern unsigned long long target_020b3f68_pair(); /* _s32_div_f, both results */
#define REMAINDER(value, divisor) SECOND_REG(target_020b3f68_pair(value, divisor))

int _s32_div_f(int, int);
int RuntimeU32Div(int, int);
void GetDateTimeFields(int day, int *year, int *month, int *dayOfMonth, int *weekday);
void SetControlVisibility(MenuSprite *, int);
void SetEntryAnimation(MenuSprite *, int animation, int frame);
void LoadCaseTilemap(CreationCase *);
void ShowCaseLengthDigits(CreationCase *, int kind);
void PlaceCase(CreationCase *);
void PlaceCaseTitle(CreationCase *, MenuSprite *);
void PlaceCaseAuthorLabel(CreationCase *, MenuSprite *);
void PlaceCaseBrandLabel(CreationCase *, MenuSprite *);
void PlaceCaseOriginLabel(CreationCase *, MenuSprite *);
void PlaceCaseSprite234(CreationCase *, int, MenuSprite *);
void PlaceCaseDateSprite(CreationCase *, int, MenuSprite *);

#define CASE_KINDS 3               /* enum SaveKind: game, record, comic */

/* Shows the date of day number `day` on six digit sprites: two each for
 * the year, the month and the day, with digit pictures of layout animation
 * `animation`. The tens of the month and the day are hidden when they are 0
 * unless `leadingZeros` is set. */
void DrawCaseDate(CreationCase *box, MenuSprite **digits, int day, unsigned char animation, unsigned char leadingZeros) {
    int year;
    int month;
    int dayOfMonth;
    int weekday;
    int visible;
    int dayVisible;
    MenuSprite *yearTens;
    MenuSprite *yearOnes;
    MenuSprite *monthOnes;
    MenuSprite *dayOnes;
    MenuSprite *monthTens;
    MenuSprite *dayTens;

    if (digits != 0) {
        year = 0;
        weekday = 0;
        month = 1;
        dayOfMonth = 1;
        GetDateTimeFields(day, &year, &month, &dayOfMonth, &weekday);
        yearTens = digits[0];
        if (yearTens != 0) {
            SetControlVisibility(yearTens, 1);
            SetEntryAnimation(digits[0], animation, _s32_div_f(year, 10));
        }
        yearOnes = digits[1];
        if (yearOnes != 0) {
            SetControlVisibility(yearOnes, 1);
            SetEntryAnimation(digits[1], animation, REMAINDER(year, 10));
        }
        monthTens = digits[2];
        if (monthTens != 0) {
            if ((leadingZeros != 0) || (RuntimeU32Div(month, 10) != 0)) {
                visible = 1;
            } else {
                visible = 0;
            }
            SetControlVisibility(monthTens, visible);
            SetEntryAnimation(digits[2], animation, _s32_div_f(month, 10));
        }
        monthOnes = digits[3];
        if (monthOnes != 0) {
            SetControlVisibility(monthOnes, 1);
            SetEntryAnimation(digits[3], animation, REMAINDER(month, 10));
        }
        dayTens = digits[4];
        if (dayTens != 0) {
            if ((leadingZeros != 0) || (RuntimeU32Div(dayOfMonth, 10) != 0)) {
                dayVisible = 1;
            } else {
                dayVisible = 0;
            }
            SetControlVisibility(dayTens, dayVisible);
            SetEntryAnimation(digits[4], animation, _s32_div_f(dayOfMonth, 10));
        }
        dayOnes = digits[5];
        if (dayOnes != 0) {
            SetControlVisibility(dayOnes, 1);
            SetEntryAnimation(digits[5], animation, REMAINDER(dayOfMonth, 10));
        }
    }
}

/* Makes the case a game's, a record's or a comic's: loads that package's
 * tilemap and puts the case and the sprites on it where the kind has them.
 * Another number keeps the kind but places everything again. */
void SetCaseKind(CreationCase *box, int kind) {
    int i;
    int j;
    MenuSprite *caseTitle;
    MenuSprite *caseAuthor;
    MenuSprite *caseBrand;
    MenuSprite *caseOriginLabel;
    MenuSprite *sprite234;
    MenuSprite *dateSprite;

    if ((kind >= 0) && (kind < CASE_KINDS)) {
        box->kind = kind;
    }
    LoadCaseTilemap(box);
    PlaceCase(box);
    caseTitle = box->caseTitle;
    if (caseTitle != 0) {
        PlaceCaseTitle(box, caseTitle);
    }
    caseAuthor = box->caseAuthor;
    if (caseAuthor != 0) {
        PlaceCaseAuthorLabel(box, caseAuthor);
    }
    caseBrand = box->caseBrand;
    if (caseBrand != 0) {
        PlaceCaseBrandLabel(box, caseBrand);
    }
    caseOriginLabel = box->caseOriginLabel;
    if (caseOriginLabel != 0) {
        PlaceCaseOriginLabel(box, caseOriginLabel);
    }
    i = 0;
    do {
        sprite234 = box->sprites234[i];
        if (sprite234 != 0) {
            PlaceCaseSprite234(box, i, sprite234);
        }
        i += 1;
    } while (i < CASE_SPRITES_234);
    j = 0;
    do {
        dateSprite = box->caseDateDigits[j];
        if (dateSprite != 0) {
            PlaceCaseDateSprite(box, j, dateSprite);
        }
        j += 1;
    } while (j < CASE_DATE_SPRITES);
    ShowCaseLengthDigits(box, box->kind);
}

/* Places one of three sprites (from x 81, 39 pixels down) on the case:
 * probably a record's length digits (CreationCase.lengthDigits). */
void PlaceCaseLengthDigit(CreationCase *box, MenuSprite *sprite, int x) {
    if (sprite != 0) {
        sprite->x = (short)(x + 81);
        sprite->y = 39;
    }
}
