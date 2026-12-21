#include "wwdiy/center.h"
void target_021f3d1c(); /* SelectStoreTab(scene, tab, keepPlace, themeOnly) */
void SetStoreShelfButtons();
void StartStoreShelfExit();
void PressShelfBack();

/* After the entry's last window: closes the shelf, back to the challenge. */
void CloseShelfAfterEntry(CenterScene *scene) {
    PressShelfBack(scene, 0);
}

/* Clamps *value to [minimum, maximum]. */
void ClampStoreValue(int *value, int minimum, int maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
}

/* The back button of the store's shelves. */
void PressStoreShelfBack(void) {
    StartStoreShelfExit();
}

/* The entry failed: closes the shelf, back to the challenge. */
void CloseShelfAfterEntryError(CenterScene *scene) {
    PressShelfBack(scene, 0);
}

/* A window over the store's shelves has closed: the buttons work again. */
void EnableStoreShelfButtons(CenterScene *scene) {
    SetStoreShelfButtons(scene, 1);
}

/* The tabs "Theme Games", "Big Name Games" and "Weekly Games". */
void PressThemeTab(CenterScene *scene) {
    target_021f3d1c(scene, CENTER_TAB_THEMES, 0, 0);
}

/* The tab "Big Name Games". */
void PressBigNameTab(CenterScene *scene) {
    target_021f3d1c(scene, CENTER_TAB_BIG_NAMES, 0, 0);
}

/* The tab "Weekly Games". */
void PressWeeklyTab(CenterScene *scene) {
    target_021f3d1c(scene, CENTER_TAB_WEEKLY, 0, 0);
}
