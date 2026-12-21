#include "wwdiy/menu_ui.h"

/* Callbacks are copied as two words. */
typedef struct { unsigned int word[2]; } CallbackWords;
#define CLEAR_CALLBACK(callback) (*(CallbackWords *)&(callback) = *(const CallbackWords *)&gNoCallback)
extern int gNoCallback;
extern int gKeyboardVtable;        /* CKeyboard's vtable */
int DestructSprite(void *);
void *DestructImageBuffer(void *);
void *ConstructSoundPlayer(void *);
void *ConstructDisplayContainer(void);
void *ConstructSpriteB(void *);
void ConstructImageBuffer(void *);
void SetControlVisibility(void *, int);
void ClearKeyboardText(Keyboard *);
void __cxa_vec_ctor(void *, int count, int size, void *constructor, void *destructor);

/* Builds a keyboard (C++ class CKeyboard): the full layout, no text, the
 * random button hidden, no callbacks. */
Keyboard *ConstructKeyboard(Keyboard *keyboard) {
    ConstructDisplayContainer();
    keyboard->list.vtable = &gKeyboardVtable;
    ConstructImageBuffer(&keyboard->keyFace);
    ConstructImageBuffer(&keyboard->keyFacePressed);
    __cxa_vec_ctor(keyboard->cellImages, KEYBOARD_CELLS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructSoundPlayer(keyboard->sound);
    __cxa_vec_ctor(keyboard->keys, KEYBOARD_KEYS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(keyboard->pageTabs, KEYBOARD_PAGES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(keyboard->sprites68A0, 10, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&keyboard->backspaceButton);
    __cxa_vec_ctor(keyboard->cells, KEYBOARD_CELLS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&keyboard->okButton);
    ConstructSpriteB(&keyboard->cancelButton);
    ConstructSpriteB(&keyboard->randomButton);
    ConstructSpriteB(&keyboard->cursor);
    ConstructSpriteB(&keyboard->keyFaceSprite);
    ConstructSpriteB(&keyboard->keyFacePressedSprite);
    keyboard->sprites.files[0] = 0;
    keyboard->sprites.files[1] = 0;
    keyboard->sprites.cells = 0;
    keyboard->sprites.animations = 0;
    keyboard->layout = KEYBOARD_LAYOUT_FULL;
    keyboard->page = 0;
    keyboard->length = 0;
    keyboard->cursorIndex = 0;
    keyboard->confirmed = 0;
    keyboard->cancelled = 0;
    keyboard->allowBlank = 0;
    SetControlVisibility(&keyboard->randomButton, 0);
    keyboard->okAnimation = 0;
    keyboard->cancelAnimation = 2;
    keyboard->alternateKeys = 0;
    ClearKeyboardText(keyboard);
    CLEAR_CALLBACK(keyboard->onConfirm);
    CLEAR_CALLBACK(keyboard->onCancel);
    CLEAR_CALLBACK(keyboard->onChange);
    keyboard->randomText = 0;
    return keyboard;
}
