/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructKeyboard main_0203aa6c_usa_typed
#define SetUpSceneBalloon main_02039d9c_usa_typed
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define DestructImageBuffer target_01ff81fc
#define gKeyboardVtable target_020c1b7c
#define DestructDisplayContainerBase target_02011b80
#define DestructSoundPlayer target_02005b70
#define ReleaseKeyboardSprites target_0203b2e8
#define SetUpTutorialBalloon target_020440cc
/* NAMES END */
#include "wwdiy/menu_ui.h"

extern int gKeyboardVtable;                /* vtable of Keyboard */

void DestructDisplayContainerBase(SceneList *list);
void DestructSoundPlayer(void *sound);
void DestructSprite(MenuSprite *sprite);
void DestructImageBuffer(CanvasSurface *surface);
void ReleaseKeyboardSprites(Keyboard *keyboard);
void SetUpTutorialBalloon(void *balloon, int cells, int animations, int firstTile);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)());

/* CKeyboard's destructor: frees what LoadKeyboard loaded, then destroys the
 * members, last to first. */
Keyboard *DestructKeyboard(Keyboard *keyboard) {
    keyboard->list.vtable = &gKeyboardVtable;
    ReleaseKeyboardSprites(keyboard);
    DestructSprite(&keyboard->keyFacePressedSprite);
    DestructSprite(&keyboard->keyFaceSprite);
    DestructSprite(&keyboard->cursor);
    DestructSprite(&keyboard->randomButton);
    DestructSprite(&keyboard->cancelButton);
    DestructSprite(&keyboard->okButton);
    __cxa_vec_cleanup(keyboard->cells, KEYBOARD_CELLS, sizeof(MenuSprite), DestructSprite);
    DestructSprite(&keyboard->backspaceButton);
    __cxa_vec_cleanup(keyboard->sprites68A0, 10, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->pageTabs, KEYBOARD_PAGES, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->keys, KEYBOARD_KEYS, sizeof(MenuSprite), DestructSprite);
    DestructSoundPlayer(keyboard->sound);
    __cxa_vec_cleanup(keyboard->cellImages, KEYBOARD_CELLS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&keyboard->keyFacePressed);
    DestructImageBuffer(&keyboard->keyFace);
    DestructDisplayContainerBase(&keyboard->list);
    return keyboard;
}

/* Sets up the scene's tutorial balloon with the scene base's own sprites. */
void SetUpSceneBalloon(SceneBase *scene) {
    SetUpTutorialBalloon(scene->panel, scene->sprites.cells, scene->sprites.animations, 0);
}
