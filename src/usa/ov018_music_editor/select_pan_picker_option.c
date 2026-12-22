typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"

void SetSongTrackPan();

/* Pan picker option handler: when `option` holds a pan other than the one
 * chosen, animates its prompt text, takes its value, moves the cursor
 * widget panPicker[5] onto it, writes the pan of the picker track in
 * every pattern (SetSongTrackPan) and plays sound effect 0xE. */
void SelectPanPickerOption(ArrangementScene *scene, MusicWidget *option) {
    u8 value;

    value = option->value;
    if (scene->pickerPan != value) {
        ShowTimedButtonHint(scene, option, 0, 0);
        scene->pickerPan = (s32) value;
        MoveDisplayObjectTo(&scene->panPicker[5], option->x, option->y, 8, 4);
        SetSongTrackPan(scene, (u8) scene->pickerTrack, (u8) scene->pickerPan);
        PlaySoundEffect(&scene->soundEffects, 0xE);
    }
}
