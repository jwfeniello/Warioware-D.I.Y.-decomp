/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPanPickerOption ov018_021f2b58_usa_m2c_sweep_sp2p4_natural_o2s
#define SetSongTrackPan target_021f4ce0
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

M2C_UNK PlaySoundEffect();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK AnimatePromptTextFromTable();
M2C_UNK SetSongTrackPan();

/* Pan picker option handler: when `option` holds a pan other than the one
 * chosen, animates its prompt text, takes its value, moves the cursor
 * widget panPicker[5] onto it, writes the pan of the picker track in
 * every pattern (SetSongTrackPan) and plays sound effect 0xE. */
void SelectPanPickerOption(ArrangementScene *scene, MusicWidget *option) {
    u8 value;

    value = option->value;
    if (scene->pickerPan != value) {
        AnimatePromptTextFromTable(scene, option, 0, 0);
        scene->pickerPan = (s32) value;
        MoveWidgetToAbsolutePositionAlt(&scene->panPicker[5], option->x, option->y, 8, 4);
        SetSongTrackPan(scene, (u8) scene->pickerTrack, (u8) scene->pickerPan);
        PlaySoundEffect(&scene->soundEffects, 0xE);
    }
}
