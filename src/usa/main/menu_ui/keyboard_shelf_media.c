#include "wwdiy/menu_ui.h"
#include "wwdiy/decls/main_system.h"

void DestructSpriteImage();
void DestructMotion();
void SetControlVisibility();
void DrawKeyboardKey();

/* Destroys a shelf item (CShelf::CMedia). */
int DestructShelfMedia(ShelfMedia *item) {
    DestructSpriteImage(item->sprite.image);
    DestructSoundPlayer(item->sprite.sound);
    DestructMotion(item->sprite.motion);
    return (int)item;
}

/* Shows or hides the button that fills in a random text (the second
 * argument, passed on in its register). */
void ShowKeyboardRandomButton(Keyboard *keyboard) {
    SetControlVisibility(&keyboard->randomButton);
}

/* KEYBOARD_HANDLER_KEY_RELEASE: draws the key as not pressed again. */
void ReleaseKeyboardKey(Keyboard *keyboard, MenuSprite *key) {
    DrawKeyboardKey(keyboard, key->id, 0);
}
