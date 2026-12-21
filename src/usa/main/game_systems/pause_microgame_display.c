#include "wwdiy/microgame_engine.h"

extern int gScreens;
void SetControlVisibility(void *, int);

/* gScreens' main BG3 scroll x (DisplaySettings.main.scroll[3][0]). */
#define MAIN_BG3_SCROLL_X (*(int *)((u8 *)&gScreens + 0xCC))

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
