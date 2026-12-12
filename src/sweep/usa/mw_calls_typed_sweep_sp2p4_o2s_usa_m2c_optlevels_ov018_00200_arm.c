/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundSlotPromptValue ov018_021f2b58_usa_m2c_sweep_sp2p4_natural_o2s
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
#define SetSoundSlotSelection target_021f4ce0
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
M2C_UNK SetSoundSlotSelection();

/* Pan picker option handler: when `option` holds a pan other than the one
 * chosen, animates its prompt text, takes its value, moves the cursor
 * widget widgets1B104[5] onto it, writes the pan of the picker track in
 * every pattern (SetSoundSlotSelection) and plays sound effect 0xE. */
void SelectSoundSlotPromptValue(ArrangementScene *scene, MusicWidget *option) {
    u8 value;

    value = option->value;
    if (scene->pickerPan != value) {
        AnimatePromptTextFromTable(scene, option, 0, 0);
        scene->pickerPan = (s32) value;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets1B104[5], option->x, option->y, 8, 4);
        SetSoundSlotSelection(scene, (u8) scene->pickerTrack, (u8) scene->pickerPan);
        PlaySoundEffect(&scene->soundEffects, 0xE);
    }
}
