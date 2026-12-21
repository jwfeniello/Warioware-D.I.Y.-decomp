#include "wwdiy/center.h"
void MI_CpuFill8();
void SetThemeGameCount();
void HighlightControl();
extern CenterWork *gCenterWork;

/* Forgets the store's themes and their games. */
void ClearThemeShelves(CenterScene *scene) {
    int theme;

    theme = 0;
    gCenterWork->store.themeCount = 0;
    do {
        SetThemeGameCount(scene, theme, 0);
        MI_CpuFill8((theme * CENTER_THEME_TEXT) + (int)gCenterWork->store.themeTexts, 0, CENTER_THEME_TEXT);
        theme += 1;
    } while (theme < CENTER_THEMES);
}

/* Draws the store menu's "Games" and "Design Challenge" unpressed. */
void ResetStoreMenuChoice(CenterScene *scene) {
    unsigned int button;

    button = CENTER_STORE_GAMES;
    do {
        HighlightControl(scene, (button * sizeof(MenuSprite)) + (void *)scene->storeSprites, 0, 1);
        button += 1;
    } while (button <= CENTER_STORE_CHALLENGE);
}
