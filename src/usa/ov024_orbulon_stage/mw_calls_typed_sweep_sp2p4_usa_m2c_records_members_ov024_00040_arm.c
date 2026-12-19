/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollOrbulonSky ov024_021ef5f8_usa_m2c_records_members_sweep_sp2p4_natural
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* Scrolls the sky of both screens to skyScroll, the top screen one screen
 * ahead of the bottom one; `scroll` 0 resets it, for the speed lines. Keeps
 * the positions within the picture, which repeats every 512 pixels. */
void ScrollOrbulonSky(OrbulonStage *stage, int scroll) {
    int position;

    if (scroll != 0) {
        position = stage->skyScroll;
        if (position >= ORBULON_PIXELS(ORBULON_SKY_HEIGHT)) {
            stage->skyScroll = position - ORBULON_PIXELS(ORBULON_SKY_HEIGHT);
            stage->skyScrollFrom -= ORBULON_PIXELS(ORBULON_SKY_HEIGHT);
            stage->skyScrollTo -= ORBULON_PIXELS(ORBULON_SKY_HEIGHT);
        }
        gScreens[SCREEN_MAIN].bgScroll[2][SCROLL_Y] = ORBULON_SCREEN_STEP - (stage->skyScroll >> 12);
        gScreens[SCREEN_SUB].bgScroll[2][SCROLL_Y] = 0 - (stage->skyScroll >> 12);
        return;
    }
    gScreens[SCREEN_MAIN].bgScroll[2][SCROLL_Y] = 0;
    gScreens[SCREEN_SUB].bgScroll[2][SCROLL_Y] = 0;
}
