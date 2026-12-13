/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundMode ov006_021e0f88_usa_recovered_types
#define SetSoundModeBySetting target_020060b8
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define SetMessageWindowText target_02043ae4
#define gSound target_020ca010
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/factory_settings.h"

int SetSoundModeBySetting();
int SetControlVisibility();
int MoveSpriteToObjectPos();
int SetEntryAnimation();
int SetMessageWindowText();
extern unsigned char gSound[];   /* the sound manager */
extern unsigned char gMessageBank[];
int GetMessageString();

/* Selects sound mode `mode` (0 or 1) on the sound screen: locks and
 * highlights its sprite and unlocks the other, applies the mode at once
 * (SetSoundModeBySetting), shows its help and moves the cursor
 * (soundOptions[2]) onto it. The lock bit is written as (selected << 31) >> 24,
 * the retail shape. */
void SelectSoundMode(FactoryScene *scene, int mode) {
    FactorySprite *option;
    int locked;
    int highlighted;
    int i;

    i = 0;
    do {
        option = &scene->soundOptions[i];
        if (mode == i) {
            locked = 1;
        } else {
            locked = 0;
        }
        option->flags = (option->flags & ~SCENE_CONTROL_LOCKED) | (((unsigned)locked << 31) >> 24);
        if (mode == i) {
            highlighted = 1;
        } else {
            highlighted = 0;
        }
        SetEntryAnimation(option, 0, highlighted);
        i += 1;
    } while (i <= 1);
    scene->soundMode = mode;
    SetSoundModeBySetting(gSound, mode);
    SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, scene->soundMode + FACTORY_MSG_SOUND_HELP));
    SetControlVisibility(&scene->soundOptions[2], 1);
    MoveSpriteToObjectPos(&scene->soundOptions[2], &scene->soundOptions[scene->soundMode], 8, 4);
}
