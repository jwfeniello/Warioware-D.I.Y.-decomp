/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneAnimCallbackPos_021def84 ov014_021def84_usa_linear_blocks
#define PlayMotionWithCallback target_0200ee5c_a539956157
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

typedef struct { u32 words[2]; } GameWords2;
extern GameWords2 gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern void PlayMotionWithCallback(void *, s32, GameWords2);

/* Virtual slot 17 of the scene: the guide's `done` becomes
 * COMIC_CB_GUIDE_ARRIVED_2 (it shows the tab's pose when the guide has
 * slid in) and SceneBase.unknown24C5 is cleared. */
void SetSceneAnimCallbackPos_021def84(ComicHome *home) {
    u32 adjust = gComicHomeCallbacks[COMIC_CB_GUIDE_ARRIVED_2].words[1];
    u32 function = gComicHomeCallbacks[COMIC_CB_GUIDE_ARRIVED_2].words[0];
    GameWords2 callback = (GameWords2){{function, (adjust - SCENE_CALLBACK_ADJUST)}};
    PlayMotionWithCallback(&home->guide, 0, callback);
    home->base.unknown24C5 = 0;
}
