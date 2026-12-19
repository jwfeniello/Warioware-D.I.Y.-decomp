/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardBackspace main_0203ba8c_usa_Function
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define PressKeyboardBackspace_data_020c1bf0 target_020c1bf0
#define gFont target_021a0a38
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define IsBlankChar target_0203ce5c
#define MoveKeyboardCursor target_0203c8e4
#define InitCanvasSurface target_01ff82f0
#define DrawKeyboardGlyph target_0203c3c8
#define UpdateKeyboardOkButton target_0203c970
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;

class Receiver;
typedef void (Receiver::*Callback)(void *);

extern "C" {
/* RTTI of CSprite (020c0544) and of the control class the handlers get
 * (020c0588), for __dynamic_cast. */
extern u8 gTypeInfoCDisplayObject[];
extern u8 gTypeInfoCSprite[];
extern const char PressKeyboardBackspace_data_020c1bf0[];   /* " ", the string the cell is drawn from */
extern u8 gFont[];
u8 *__dynamic_cast(void *, void *, void *, int);
void SetSpriteAnimationIndex(void *, int);
void PlaySoundEffect(void *, int);
int IsBlankChar(void *, void *);
void MoveKeyboardCursor(void *, int);
void InitCanvasSurface(void *, int, int);
/* (keyboard, sprite, clear, pressed face, image, font, &text, queue): draws
 * the next character of `text` into the sprite's characters. */
void DrawKeyboardGlyph(void *, void *, int, int, void *, void *, void *, int);
void UpdateKeyboardOkButton(void *);
}

#pragma always_inline on
/* Whether a text cell holds a character that can be seen. */
static inline bool IsFilled(Keyboard *keyboard, u8 *cell) {
    return IsBlankChar(keyboard, cell) == 0;
}

/* The backspace button's press handler: shows the button pressed and
 * plays KEYBOARD_SOUND_BACKSPACE; unless the text is empty, moves the
 * cursor back one cell if its cell is blank, empties the cursor's cell and
 * draws it blank, calls onChange and updates OK. */
extern "C" void PressKeyboardBackspace(Keyboard *keyboard, u8 *source) {
    if (source)
        source = __dynamic_cast(source, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    SetSpriteAnimationIndex(((MenuSprite *)source)->image, KEYBOARD_ANIM_BACKSPACE + 1);
    PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_BACKSPACE);
    if (keyboard->cursorIndex == 0 && keyboard->text[keyboard->cursorIndex][0] == 0)
        return;
    if (!IsFilled(keyboard, keyboard->text[keyboard->cursorIndex])) {
        if (keyboard->cursorIndex >= 1) {
            keyboard->cursorIndex = keyboard->cursorIndex - 1;
            MoveKeyboardCursor(keyboard, 0);
        }
    }
    for (int i = 0; i < KEYBOARD_CELL_BYTES; i++)
        keyboard->text[keyboard->cursorIndex][i] = 0;
    const char *blank = PressKeyboardBackspace_data_020c1bf0;
    InitCanvasSurface(&keyboard->cellImages[keyboard->cursorIndex], 2, 2);
    DrawKeyboardGlyph(keyboard, &keyboard->cells[keyboard->cursorIndex], 1, 0,
              &keyboard->cellImages[keyboard->cursorIndex], gFont, &blank, 1);
    Receiver *receiver = (Receiver *)keyboard->list.receiver;
    if (receiver != 0 && *(Callback *)&keyboard->onChange != 0)
        (receiver->*(*(Callback *)&keyboard->onChange))(keyboard);
    UpdateKeyboardOkButton(keyboard);
}
