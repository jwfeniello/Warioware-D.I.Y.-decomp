/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructKeyboard main_0203a888_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructSpriteB target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructSprite target_02012898
#define ConstructImageBuffer target_01ff81c4
#define gNoCallback target_020bfc00
#define gKeyboardVtable target_020c1b7c
#define DestructImageBuffer target_01ff81fc
#define ConstructSoundPlayer target_02005b54
#define ConstructDisplayContainer target_0200fe84
#define SetControlVisibility target_0200ea20
#define ClearKeyboardText target_0203ca04
/* NAMES END */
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
void ConstructArrayElements(void *, int count, int size, void *constructor, void *destructor);

/* Builds a keyboard (C++ class CKeyboard): the full layout, no text, the
 * random button hidden, no callbacks. */
Keyboard *ConstructKeyboard(Keyboard *keyboard) {
    ConstructDisplayContainer();
    keyboard->list.vtable = &gKeyboardVtable;
    ConstructImageBuffer(&keyboard->keyFace);
    ConstructImageBuffer(&keyboard->keyFacePressed);
    ConstructArrayElements(keyboard->cellImages, KEYBOARD_CELLS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructSoundPlayer(keyboard->sound);
    ConstructArrayElements(keyboard->keys, KEYBOARD_KEYS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructArrayElements(keyboard->pageTabs, KEYBOARD_PAGES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructArrayElements(keyboard->sprites68A0, 10, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructSpriteB(&keyboard->backspaceButton);
    ConstructArrayElements(keyboard->cells, KEYBOARD_CELLS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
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
