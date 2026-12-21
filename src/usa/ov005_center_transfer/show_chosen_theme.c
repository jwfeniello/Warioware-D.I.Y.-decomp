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
