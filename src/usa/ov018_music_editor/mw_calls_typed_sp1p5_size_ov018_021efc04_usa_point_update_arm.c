/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundControlPositionAndHide ov018_021efc04_usa_point_update
#define gArrangementCallbacks target_0220a244
#define StartMotionDelay target_0200f274
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gArrangementCallbacks[]; /* the scene's callback table */
void StartMotionDelay(void *, s32);
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, s32, s32, s32);

/* Button handler: restarts the animation of the scene base at 0x38 (8),
 * installs table handler 7 in callbackEC and sets bit 7 of flags58. */
void InitSoundControlPositionAndHide(ArrangementScene *scene, MusicWidget *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartMotionDelay(&scene->vtable38, 8);
    {
        MusicCallback cb;
        cb.word[0] = gArrangementCallbacks[7].word[0];
        cb.word[1] = gArrangementCallbacks[7].word[1] - 0x70;
        scene->callbackEC = cb;
    }
    scene->flags58 |= 0x80;
}
