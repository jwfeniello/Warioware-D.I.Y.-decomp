/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawKeyboardKeys main_0203c1b8_usa_Function
#define GetKeyboardKeyString target_0203cccc
#define SetControlVisibility target_0200ea20
#define gFont target_021a0a38
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define DrawKeyboardGlyph target_0203c3c8
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

extern "C" {
extern u8 gFont[];
u8 *GetKeyboardKeyString(void *);
void SetControlVisibility(void *, int);
void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int, int);
/* (keyboard, sprite, clear, pressed face, image, font, &text, queue): draws
 * the next character of `text` into the sprite's characters. */
void DrawKeyboardGlyph(void *, void *, int, int, void *, void *, void *, int);
}

/* Key grid origins by layout (pixels). */
#define KEYS_FULL_X 0x2c
#define KEYS_FULL_Y 0x54
#define KEYS_NUMBERS_X 0x4c
#define KEYS_NUMBERS_Y 0x6c

/* Draws the keys of the current page: hides all 65 keys, then shows one
 * key per character of the page's string (GetKeyboardKeyString), drawn
 * on the key face, in rows of 13 keys 16 pixels apart from the layout's
 * origin. */
extern "C" void DrawKeyboardKeys(Keyboard *keyboard) {
    u8 *text = GetKeyboardKeyString(keyboard);
    u8 *font = gFont;
    for (int i = 0; i < KEYBOARD_KEYS; i++)
        SetControlVisibility(&keyboard->keys[i], 0);
    CanvasSurface image;
    ConstructImageBuffer(&image);
    InitCanvasSurface(&image, 2, 2);
    for (int i = 0; i < KEYBOARD_KEYS; i++) {
        if (text == 0 || *text == 0)
            break;
        DrawKeyboardGlyph(keyboard, &keyboard->keys[i], 0, 0, &image, font, &text, 0);
        SetControlVisibility(&keyboard->keys[i], 1);
        if (keyboard->layout == KEYBOARD_LAYOUT_FULL) {
            keyboard->keys[i].x = (i % KEYBOARD_KEY_COLUMNS) * KEYBOARD_KEY_PITCH + KEYS_FULL_X;
            keyboard->keys[i].y = (i / KEYBOARD_KEY_COLUMNS) * KEYBOARD_KEY_PITCH + KEYS_FULL_Y;
        } else {
            keyboard->keys[i].x = (i % KEYBOARD_KEY_COLUMNS) * KEYBOARD_KEY_PITCH + KEYS_NUMBERS_X;
            keyboard->keys[i].y = (i / KEYBOARD_KEY_COLUMNS) * KEYBOARD_KEY_PITCH + KEYS_NUMBERS_Y;
        }
    }
    DestructImageBuffer(&image);
}
