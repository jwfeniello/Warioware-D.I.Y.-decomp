/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransitionAndSetCursor_021ef888 ov018_021ef888_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback target_0220a244[]; /* the scene's callback table */
void RestartControlAnimation(void *, s32);
void ActivateButtonAndPlaySound(ArrangementScene *, MusicWidget *, s32, s32, s32);

/* Button handler: restarts the animation of the scene base at 0x38 (8),
 * installs table handler 33 in callbackEC, sets bit 7 of flags58 and
 * clears bit 0 of the motion flags (+0x2C, as in widgets) of object0C84. */
void StartTransitionAndSetCursor_021ef888(ArrangementScene *scene, MusicWidget *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    RestartControlAnimation(&scene->vtable38, 8);
    {
        MusicCallback cb;
        cb.word[0] = target_0220a244[33].word[0];
        cb.word[1] = target_0220a244[33].word[1] - 0x70;
        scene->callbackEC = cb;
    }
    scene->flags58 |= 0x80;
    scene->object0C84[0x2C] &= ~1;
}
