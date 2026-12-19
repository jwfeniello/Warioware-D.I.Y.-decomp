/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowChosenTheme ov005_021f3868_usa_m2c_sweep_sp2p4_byte_s
#define HighlightControl target_02201a5c
#define DrawThemeFlagNumbers target_021f5654
#define DrawThemeDates target_021f57c4
#define DrawThemeTitle target_021f5970
/* NAMES END */
#include "wwdiy/center.h"
void DrawThemeFlagNumbers();
void DrawThemeDates();
void DrawThemeTitle();
void HighlightControl();

/* Shows the chosen theme: the "#" flags with `flag` pressed, their numbers,
 * the theme's dates and its text. */
void ShowChosenTheme(CenterScene *scene, MenuSprite *flag) {
    int theme;

    theme = 0;
    do {
        HighlightControl(scene, (theme * sizeof(MenuSprite)) +
                                               (void *)(scene->storeSprites + CENTER_STORE_THEME_NEXT), 0, 1);
        theme += 1;
    } while (theme < CENTER_THEMES);
    HighlightControl(scene, flag, 1, 0);
    DrawThemeFlagNumbers(scene);
    DrawThemeDates(scene);
    DrawThemeTitle(scene);
}
