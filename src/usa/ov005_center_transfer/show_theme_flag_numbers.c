#include "wwdiy/center.h"
#include "wwdiy/decls/main_graphics.h"

/* Shows or hides the digits on the theme flags. */
void ShowThemeFlagNumbers(CenterScene *scene, int show) {
    int theme;
    int digit;

    theme = 0;
    do {
        digit = 0;
next:
        SetControlVisibility((digit * sizeof(MenuSprite)) +
                                 ((theme * (2 * sizeof(MenuSprite))) + (void *)scene->storeDigits), show);
        digit += 1;
        if (digit < 2) {
            goto next;
        }
        theme += 1;
    } while (theme < CENTER_THEMES);
}
