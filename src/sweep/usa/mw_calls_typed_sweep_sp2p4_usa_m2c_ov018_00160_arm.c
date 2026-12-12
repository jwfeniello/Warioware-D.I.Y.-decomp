/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSongOptionButton ov018_021ef248_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define GetCurrentSoundSelectionValue target_021f78e4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define gMusicSong target_021a2c1c
#define IsSoundOptionFlag3Clear target_021f7a04
#define SaveSongUndoSnapshot target_021f4584
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music.h"

SetControlVisibility();
MoveWidgetToAbsolutePositionAlt();
ActivateButtonAndPlaySound();
AnimatePromptTextFromTable();
SaveSongUndoSnapshot();
extern MusicSong *gMusicSong;
s32 GetCurrentSoundSelectionValue();
s32 IsSoundOptionFlag3Clear();

/* Unless IsSoundOptionFlag3Clear returns 0: saves an undo snapshot and flips
 * the song's option flag, based on GetCurrentSoundSelectionValue (nonzero
 * clears it, zero sets it), updating the button, its prompt text, the two
 * controls at 0xda14/0xdb84 and the widget at 0xd5c4. Then stores the new
 * GetCurrentSoundSelectionValue at 0x1c5e8. */
void ToggleSongOptionButton(u8 *scene, void *button) {
    if (IsSoundOptionFlag3Clear() == 0) {
        return;
    }
    SaveSongUndoSnapshot(scene);
    if (GetCurrentSoundSelectionValue(scene) != 0) {
        ActivateButtonAndPlaySound(scene, button, 0, 3, 0);
        AnimatePromptTextFromTable(scene, button, 1, 0);
        gMusicSong->option = 0;
        SetControlVisibility(scene + 0xDA14, 1);
        SetControlVisibility(scene + 0xDB84, 0);
        MoveWidgetToAbsolutePositionAlt(scene + 0xD5C4, 0xA2, -0x15, 8, 4);
    } else {
        ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
        AnimatePromptTextFromTable(scene, button, 0, 0);
        gMusicSong->option = 1;
        SetControlVisibility(scene + 0xDA14, 0);
        SetControlVisibility(scene + 0xDB84, 1);
        MoveWidgetToAbsolutePositionAlt(scene + 0xD5C4, 0xA2, 0xB, 8, 4);
    }
    *(s32 *)(scene + 0x1C5E8) = GetCurrentSoundSelectionValue(scene);
}
