/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressKeyboardPageTab main_0203ba58_usa_m2c_consensus_sweep_sp2p4_byte
#define UpdateKeyboardOkButton main_0203c970_usa_m2c_consensus_sweep_sp2p4_byte
#define SetMotionReverse target_0200ee2c
#define IsKeyboardTextFull target_0203cc40
#define IsKeyboardTextBlank target_0203cd60
#define PlaySoundEffect target_02005ba4
#define SetKeyboardPage target_0203b2b8
/* NAMES END */
#include "wwdiy/menu_ui.h"

int IsKeyboardTextFull(Keyboard *);
int IsKeyboardTextBlank(Keyboard *);
void PlaySoundEffect(void *sound, int);
void SetMotionReverse(MenuSprite *, int);
void SetKeyboardPage(Keyboard *, int);

/* KEYBOARD_HANDLER_PAGE: shows the page of the tab pressed. */
void PressKeyboardPageTab(Keyboard *keyboard, MenuSprite *tab) {
    unsigned char page;

    page = tab->id;
    if (keyboard->page == page) {
        return;
    }
    SetKeyboardPage(keyboard, (int)page);
    PlaySoundEffect(keyboard->sound, KEYBOARD_SOUND_PAGE);
}

/* Enables or greys out OK: in the number layout every cell must be filled;
 * otherwise a blank text is accepted only if the scene allows it, there was
 * a text to go back to, or the random button can make one. */
void UpdateKeyboardOkButton(Keyboard *keyboard) {
    int layout;
    int enabled;

    layout = keyboard->layout;
    switch (layout) {
    case KEYBOARD_LAYOUT_FULL:
        if ((keyboard->allowBlank != 0) || (IsKeyboardTextBlank(keyboard) == 0) || (keyboard->original[0][0] != 0)
            || MENU_CONTROL_BITS(&keyboard->randomButton)->visible != 0) {
            enabled = 1;
        } else {
            enabled = 0;
        }
        SetMotionReverse(&keyboard->okButton, enabled);
        return;
    case KEYBOARD_LAYOUT_NUMBERS:
        SetMotionReverse(&keyboard->okButton, IsKeyboardTextFull(keyboard));
        return;
    }
}
