typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gArrangementCallbacks[]; /* the scene's callback table */
extern s32 gArrangementSelectedSlot;             /* selected slot */
void StartDisplayFade(void *, s32, s32, s32, s32);
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, s32, s32, s32);
s32 IsArrangementBarEditable(ArrangementScene *, s32);

/* Button handler: presses `button` (state 1, or 3 when the selected slot's
 * bar may not be edited), shows the list control and gives it table
 * handler 63. */
void OpenArrangementBarMenu(ArrangementScene *scene, MusicWidget *button) {
    s32 state;

    if (IsArrangementBarEditable(scene, gArrangementSelectedSlot) != 0) {
        state = 1;
    } else {
        state = 3;
    }
    ShowButtonStateAndPlaySound(scene, button, 0, state, 0);
    StartDisplayFade(scene->listControl, 2, 0x10, 8, 1);
    {
        MusicCallback cb;
        cb.word[0] = gArrangementCallbacks[63].word[0];
        cb.word[1] = gArrangementCallbacks[63].word[1] - 0x70;
        ((MusicListControl *)scene->listControl)->callback = cb;
    }
}
