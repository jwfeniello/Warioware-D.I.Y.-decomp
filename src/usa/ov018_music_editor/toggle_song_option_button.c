typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/ov018_music_editor.h"

SetControlVisibility();
MoveDisplayObjectTo();
ShowButtonStateAndPlaySound();
ShowTimedButtonHint();
SaveSongUndoSnapshot();
extern MusicSong *gMusicSong;
s32 GetShownSongOption();

/* Unless IsSoundOptionFlag3Clear returns 0: saves an undo snapshot and flips
 * the song's option flag, based on GetShownSongOption (nonzero
 * clears it, zero sets it), updating the button, its prompt text, which of
 * widgetsCE94[8] and [9] is shown and the position of widgetsCE94[5]. Then
 * stores the new value in timing.option. */
void ToggleSongOptionButton(ArrangementScene *scene, MusicWidget *button) {
    if (IsSoundOptionFlag3Clear() == 0) {
        return;
    }
    SaveSongUndoSnapshot(scene);
    if (GetShownSongOption(scene) != 0) {
        ShowButtonStateAndPlaySound(scene, button, 0, 3, 0);
        ShowTimedButtonHint(scene, button, 1, 0);
        gMusicSong->option = 0;
        SetControlVisibility(&scene->widgetsCE94[8], 1);
        SetControlVisibility(&scene->widgetsCE94[9], 0);
        MoveDisplayObjectTo(&scene->widgetsCE94[5], 0xA2, -0x15, 8, 4);
    } else {
        ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
        ShowTimedButtonHint(scene, button, 0, 0);
        gMusicSong->option = 1;
        SetControlVisibility(&scene->widgetsCE94[8], 0);
        SetControlVisibility(&scene->widgetsCE94[9], 1);
        MoveDisplayObjectTo(&scene->widgetsCE94[5], 0xA2, 0xB, 8, 4);
    }
    scene->timing.option = GetShownSongOption(scene);
}
