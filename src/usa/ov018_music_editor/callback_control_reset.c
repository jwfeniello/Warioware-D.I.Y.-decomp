typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
void SetArrangementMode(void *, u32);

/* Ends an end-marker drag: clears the callback of `widget`, bit 7 of
 * flags58 and endDragActive. */
void ResetCallbackAndClearFlags(ArrangementScene *scene, MusicWidget *widget) {
    widget->callback = gNoCallback;
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
    scene->endDragActive = 0;
}

/* Ends a bar drag: clears bit 7 of flags58 and barDragActive, clears the
 * callback of `widget` and returns to ARRANGE_NORMAL. */
void ResetSoundControlState(ArrangementScene *scene, MusicWidget *widget) {
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
    scene->barDragActive = 0;
    widget->callback = gNoCallback;
    SetArrangementMode(scene, ARRANGE_NORMAL);
}
