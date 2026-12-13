/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneExitAnimation_021def50 ov014_021def50_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;

typedef struct { u32 word[2]; } Copy2;
extern Copy2 gNoCallback;
void PlayMotionWithCallback();

/* Virtual slot 16 of the scene: clears the guide's `done` callback and sets
 * SceneBase.unknown24C5 (slot 17 sets the callback and clears it). */
void StartSceneExitAnimation_021def50(ComicHome *home) {
    PlayMotionWithCallback(&home->guide, 0, gNoCallback);
    home->base.unknown24C5 = 1;
}
