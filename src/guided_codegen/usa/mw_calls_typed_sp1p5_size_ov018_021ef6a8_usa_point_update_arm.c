/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenArrangementBarMenu ov018_021ef6a8_usa_point_update
#define gArrangementSelectedSlot target_021a2bfc
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define IsArrangementBarEditable target_021f7a8c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback target_0220a244[]; /* the scene's callback table */
extern s32 gArrangementSelectedSlot;             /* selected slot */
void ShowControlWithParams(void *, s32, s32, s32, s32);
void ActivateButtonAndPlaySound(ArrangementScene *, MusicWidget *, s32, s32, s32);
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
    ActivateButtonAndPlaySound(scene, button, 0, state, 0);
    ShowControlWithParams(scene->listControl, 2, 0x10, 8, 1);
    {
        MusicCallback cb;
        cb.word[0] = target_0220a244[63].word[0];
        cb.word[1] = target_0220a244[63].word[1] - 0x70;
        ((MusicListControl *)scene->listControl)->callback = cb;
    }
}
