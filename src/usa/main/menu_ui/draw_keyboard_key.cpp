#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_menu_ui.h"
typedef unsigned char u8;

/* NitroSystem's font (NNSG2dFont): its resource and the function that
 * reads one character code from a string and moves past it. */
struct Font {
    void *resource;
    int (*nextCharacter)(u8 **);
};


/* Redraws key `index` of the current page, on the pressed face if
 * `pressed` (the key's press and release handlers). */
extern "C" void DrawKeyboardKey(Keyboard *keyboard, int index, int pressed) {
    u8 *text = GetKeyboardKeyString(keyboard);
    Font *font = (Font *)gFont; /* gFont as scene.h declares it */
    for (int i = 0; i < index; i++) {
        font->nextCharacter(&text);
        while (*text == '\r' || *text == '\n')
            text++;
    }
    CanvasSurface image;
    ConstructImageBuffer(&image);
    InitCanvasSurface(&image, 2, 2);
    DrawKeyboardGlyph(keyboard, &keyboard->keys[index], 0, pressed, &image, font, &text, 0);
    DestructImageBuffer(&image);
}
