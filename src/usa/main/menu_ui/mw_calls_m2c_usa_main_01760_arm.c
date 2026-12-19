/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructShelfMedia main_0203d6e4_usa_m2c
#define ShowKeyboardRandomButton main_0203cd4c_usa_m2c
#define ReleaseKeyboardKey main_0203c1a4_usa_m2c
#define DestructSoundPlayer target_02005b70
#define DestructSpriteImage target_02009ec8
#define DestructMotion target_0200cd04
#define SetControlVisibility target_0200ea20
#define DrawKeyboardKey target_0203c304
/* NAMES END */
#include "wwdiy/menu_ui.h"

void DestructSoundPlayer();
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
