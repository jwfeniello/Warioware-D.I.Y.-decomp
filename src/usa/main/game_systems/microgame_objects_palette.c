#include "wwdiy/microgame_engine.h"
#include "wwdiy/decls/main_graphics.h"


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
