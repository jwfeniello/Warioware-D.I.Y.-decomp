#include "wwdiy/microgame_engine.h"
#include "wwdiy/scene.h"
#include "wwdiy/decls/main_graphics.h"

extern ScreenSettings gScreens[2];

/* gScreens' main BG3 scroll x (DisplaySettings.main.scroll[3][0]). */
#define MAIN_BG3_SCROLL_X (gScreens[SCREEN_MAIN].bgScroll[3][0])

/* Display slot 5, called when the microgame is paused: puts the background
 * and the sprites back where they are when the screen does not shake and
 * hides the confetti. ResumeMicrogameDisplay (slot 6) undoes the latter. */
void PauseMicrogameDisplay(MicrogameDisplay *display) {
    u8 *base;
    int object;
    u8 *particles;

    object = 0;
    MAIN_BG3_SCROLL_X = 0;
    do {
        base = DISPLAY_SHIFTED_BASE(display, object);
        object += 1;
        DISPLAY_SHIFTED_SPRITE(base)->shakeX = 0;
    } while (object < MICROGAME_OBJECTS);
    particles = display->particles;
    if (particles == 0) {
        return;
    }
    SetControlVisibility(particles, 0);
}
