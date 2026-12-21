#include "wwdiy/title_screen.h"
typedef int s32;

 RequestSceneMode();
 FreeTitleSceneResources();
 SetBothScreensBrightness();

/* Sets the fade level of the given layers (SetBothScreensBrightness), clamped
 * to -16..0 (fading to black, probably). */
void SetTitleBrightnessDark(TitleScreen *title, s32 layers, s32 level) {
    s32 clamped;

    clamped = level;
    if (clamped > 0) {
        clamped = 0;
    }
    if (clamped < -TITLE_FADE_MAX) {
        clamped = -TITLE_FADE_MAX;
    }
    SetBothScreensBrightness(title, layers, clamped);
}

/* Calls FreeTitleSceneResources (a callback slot of the scene). */
void CallFreeTitleSceneResources(void) {
    FreeTitleSceneResources();
}

/* Leaves the title for the main menu (TITLE_CALLBACK_LEAVE). */
void LeaveTitleForMainMenu(TitleScreen *title) {
    RequestSceneMode(title->base.manager, SCENE_MODE_MAIN_MENU);
}

/* Sets the fade level of the given layers, clamped to 0..16 (fading to
 * white, probably). */
void SetTitleBrightnessLight(TitleScreen *title, s32 layers, s32 level) {
    s32 clamped;

    clamped = level;
    if (clamped > TITLE_FADE_MAX) {
        clamped = TITLE_FADE_MAX;
    }
    if (clamped < 0) {
        clamped = 0;
    }
    SetBothScreensBrightness(title, layers, clamped);
}
