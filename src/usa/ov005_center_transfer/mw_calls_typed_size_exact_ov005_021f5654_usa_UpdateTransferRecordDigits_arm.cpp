/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThemeFlagNumbers ov005_021f5654_usa_UpdateTransferRecordDigits
#define ParseNumberText target_021dea28
#define NNS_G2dGetAnimCtrlCurrentFrame target_02088938
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center.h"
/* The two digits on a flag, ones first. */
struct Digits {
    MenuSprite item[2];
};
/* A theme's file, whose name has the number after "TH". */
struct ThemeFile {
    char prefix[CENTER_FILE_NUMBER], number[sizeof(CenterNdFile) - CENTER_FILE_NUMBER];
};
extern "C" {
extern CenterWork *gCenterWork;
int ParseNumberText(char *), NNS_G2dGetAnimCtrlCurrentFrame(void *);
void SetSpriteAnimationIndex(void *, short), SetControlVisibility(void *, int);
}
/* Moves a sprite to (x, y). */
static inline void place(MenuSprite *sprite, short x, short y) {
    sprite->x = x;
    sprite->y = y;
}

/* Writes the themes' numbers on the "#" flags. The digits of the chosen
 * flag sit a pixel lower to the right, two while its picture is pressed
 * (frame 0). */
extern "C" void DrawThemeFlagNumbers(CenterScene *scene) {
    int theme;
    int visible;
    int previous;
    int value;
    int n;
    int digit;
    MenuSprite *sprite;
    int shift;
    MenuSprite *flag;
    Digits *digits;
    for (theme = 0; theme < CENTER_THEMES; theme++) {
        visible = (unsigned)theme < gCenterWork->store.themeCount;
        if (visible)
            value = ParseNumberText(((ThemeFile *)gCenterWork->store.themeFiles)[theme].number);
        else
            value = 0;
        flag = &scene->storeSprites[theme + CENTER_STORE_THEME_NEXT];
        shift = theme == gCenterWork->store.theme;
        if (shift && !NNS_G2dGetAnimCtrlCurrentFrame(flag->image + 0x20))
            shift++;
        digits = &((Digits *)scene->storeDigits)[theme];
        for (n = 0; n < 2; n++) {
            previous = value;
            value /= 10;
            digit = previous - value * 10;
            sprite = &digits->item[n];
            place(sprite, shift + (flag->x + 5 - n * 7), shift + (flag->y + 6));
            SetSpriteAnimationIndex(sprite->image, digit + 34);
            SetControlVisibility(sprite, visible && (digit || previous));
        }
    }
}
