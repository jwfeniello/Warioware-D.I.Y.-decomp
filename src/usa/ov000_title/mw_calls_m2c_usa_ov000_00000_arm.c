/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTitleBrightnessDark ov000_021e1208_usa_m2c
#define CallFreeTitleSceneResources ov000_021e0854_usa_m2c
#define LeaveTitleForMainMenu ov000_021e1044_usa_m2c
#define SetTitleBrightnessLight ov000_021e1228_usa_m2c
#define SetBothScreensBrightness target_021e1244
#define FreeTitleSceneResources target_021e0f54
#define RequestSceneMode target_02002298
/* NAMES END */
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
