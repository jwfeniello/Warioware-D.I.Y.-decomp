/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThemeDates ov005_021f57c4_usa_UpdateTransferRecordDigits
#define ParseDateText target_021de888
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SplitNumberIntoDigits target_021de7d4
/* NAMES END */
#include "wwdiy/center.h"
/* [date][month, day reversed][digit, ones first] */
typedef MenuSprite DigitGrid[2][2][2];
extern "C" {
extern CenterWork *gCenterWork;
void ParseDateText(void *, int *, int *, char *), SplitNumberIntoDigits(int *, int, int),
    SetSpriteAnimationIndex(void *, short), SetControlVisibility(void *, int);
}

/* A theme's file name with its two dates. */
struct ThemeFile {
    char prefix[CENTER_FILE_DATE], first[CENTER_FILE_END_DATE - CENTER_FILE_DATE],
        second[sizeof(CenterNdFile) - CENTER_FILE_END_DATE];
};

/* Shows the two dates (month and day) in the chosen theme's file name,
 * probably the first and last day of its entries; dashes (animation 44)
 * when there is no theme. */
extern "C" void DrawThemeDates(CenterScene *scene) {
    int date, part, place, digit;
    MenuSprite(*dateDigits)[2][2];
    MenuSprite(*partDigits)[2];
    MenuSprite *sprite;
    if (gCenterWork->store.themeCount) {
        date = 0;
        do {
            int values[2], digits[2]; /* values: day, month */
            if (date == 0)
                ParseDateText(
                    0, values + 1, values,
                    ((ThemeFile *)gCenterWork->store.themeFiles)[gCenterWork->store.theme].first);
            else
                ParseDateText(
                    0, values + 1, values,
                    ((ThemeFile *)gCenterWork->store.themeFiles)[gCenterWork->store.theme].second);
            dateDigits = &(*(DigitGrid *)&scene->storeCountDigits)[date];
            part = 0;
            do {
                SplitNumberIntoDigits(digits, 2, values[part]);
                partDigits = &(*dateDigits)[part];
                place = 0;
                do {
                    digit = digits[place];
                    sprite = &(*partDigits)[place];
                    SetSpriteAnimationIndex(sprite->image, digit + 34);
                    SetControlVisibility(sprite, place == 0 || digit > 0);
                    ++place;
                } while (place < 2);
                ++part;
            } while (part < 2);
            ++date;
        } while (date < 2);
        return;
    }
    {
        int date2, part2, place2;
        MenuSprite(*dateDigits2)[2][2];
        MenuSprite(*partDigits2)[2];
        MenuSprite *sprite2;
        date2 = 0;
        do {
            dateDigits2 = &(*(DigitGrid *)&scene->storeCountDigits)[date2];
            part2 = 0;
            do {
                partDigits2 = &(*dateDigits2)[part2];
                place2 = 0;
                do {
                    sprite2 = &(*partDigits2)[place2];
                    SetSpriteAnimationIndex(sprite2->image, 44);
                    SetControlVisibility(sprite2, place2 == 0);
                    ++place2;
                } while (place2 < 2);
                ++part2;
            } while (part2 < 2);
            ++date2;
        } while (date2 < 2);
    }
}
