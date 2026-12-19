/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMicrogameObjectsPalette main_02034460_usa_m2c
#define SetMicrogameObjectsVisible main_02034430_usa_m2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void SetControlVisibility();

/* Gives all object sprites of a display the OBJ palette row `palette`. */
void SetMicrogameObjectsPalette(MicrogameDisplay *display, u16 palette) {
    u8 *base;
    int object;

    object = 0;
    do {
        base = DISPLAY_SHIFTED_BASE(display, object);
        object += 1;
        DISPLAY_SHIFTED_SPRITE(base)->palette = palette;
    } while (object < MICROGAME_OBJECTS);
}

/* Shows or hides all object sprites of a display. */
void SetMicrogameObjectsVisible(MicrogameDisplay *display, int visible) {
    int object;

    object = 0;
    do {
        SetControlVisibility(&display->sprites[object], visible);
        object += 1;
    } while (object < MICROGAME_OBJECTS);
}
