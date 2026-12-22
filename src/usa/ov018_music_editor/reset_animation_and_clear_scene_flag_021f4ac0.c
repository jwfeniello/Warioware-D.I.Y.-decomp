typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_graphics.h"

extern MusicCallback gNoCallback; /* empty callback */

/* Clears callbackA4 of `widget`, updates its motion timer and clears bit 7
 * of the scene's flags58. */
void ResetAnimationAndClearSceneFlag_021f4ac0(ArrangementScene *scene, MusicWidget *widget) {
    widget->callbackA4 = gNoCallback;
    ClearMotion(widget->motion);
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
}
