/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawKeyboardKey main_0203c304_usa_Function
#define GetKeyboardKeyString target_0203cccc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define DrawKeyboardGlyph target_0203c3c8
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

/* NitroSystem's font (NNSG2dFont): its resource and the function that
 * reads one character code from a string and moves past it. */
struct Font {
    void *resource;
    int (*nextCharacter)(u8 **);
};

extern "C" {
u8 *GetKeyboardKeyString(void *);
void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int, int);
/* (keyboard, sprite, clear, pressed face, image, font, &text, queue): draws
 * the next character of `text` into the sprite's characters. */
void DrawKeyboardGlyph(void *, void *, int, int, void *, void *, void *, int);
}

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
