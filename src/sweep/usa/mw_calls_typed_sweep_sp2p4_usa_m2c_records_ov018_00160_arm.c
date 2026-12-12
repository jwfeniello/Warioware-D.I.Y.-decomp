/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TogglePlayButton ov018_021ef384_usa_m2c_records_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, MusicWidget *, s32, s32);

/* Toggles gridFlags[2] from `button`. Turning it off shows sprite 0xAE on
 * widgetsCE94[10], moves that widget to y = 110 and plays sound 0x4B;
 * turning it on shows sprite 0xB0, moves it next to the picker track
 * (y = 70 + 20 * pickerTrack) and plays sound 0x4A. The prompt text entry
 * is 1 when off, 0 when on. The fifth ActivateButtonAndPlaySound argument
 * goes through a local, as the retail code passes it on the stack. */
void TogglePlayButton(ArrangementScene *scene, MusicWidget *button) {
    s32 outgoing_0;
    s32 entry;

    if (scene->gridFlags[2] != 0) {
        scene->gridFlags[2] = 0;
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(scene, button, 0U, 1, outgoing_0);
        SetSpriteAnimationIndex(scene->widgetsCE94[10].image, 0xAE);
        scene->widgetsCE94[10].y = 0x6E;
        PlaySoundEffect(&scene->soundEffects, 0x4B);
    } else {
        scene->gridFlags[2] = 1;
        outgoing_0 = 2;
        ActivateButtonAndPlaySound(scene, button, 1U, 1, outgoing_0);
        SetSpriteAnimationIndex(scene->widgetsCE94[10].image, 0xB0);
        scene->widgetsCE94[10].y = (s16) ((scene->pickerTrack * 20) + 70);
        PlaySoundEffect(&scene->soundEffects, 0x4A);
    }
    if (scene->gridFlags[2] == 0) {
        entry = 1;
    } else {
        entry = 0;
    }
    AnimatePromptTextFromTable(scene, button, entry, 0);
}
