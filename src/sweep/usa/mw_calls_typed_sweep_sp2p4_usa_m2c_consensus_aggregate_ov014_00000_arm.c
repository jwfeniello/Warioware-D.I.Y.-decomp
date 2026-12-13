/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef struct { u32 word[2]; } Copy2;
extern Copy2 gNoCallback;
extern s32 gComicHomeTab;
extern s32 gComicGuidePose;
extern s32 gComicSelectedPanel;
extern u8 gComicImporting;
void ShowControlWithParams(void *control, s32 mode, s32 frames, s32, u8);
/* func_ov014_021defd8 (not matched): loads the screen's files and builds
 * its controls (SetUpComicHome). */
void target_021defd8(ComicHome *home);

/* Virtual slot 2 of the scene, its start (proposed InitializeComicHome).
 * Unless the scene manager's mode (manager + COMIC_MANAGER_MODE) is
 * COMIC_MODE_SHIP (probably: back from the ship screen), it starts on the
 * panels tab with panel 0 chosen and no import running. Then sets the
 * screen up and fades in. */
void ov014_021ded04_usa_m2c_consensus_sweep_sp2p4_aggregate(ComicHome *home) {
    if (*(s32 *)((u8 *)home->base.manager + COMIC_MANAGER_MODE) != COMIC_MODE_SHIP) {
        gComicHomeTab = COMIC_TAB_PANELS;
        gComicGuidePose = COMIC_GUIDE_PANELS;
        gComicSelectedPanel = 0;
        gComicImporting = 0;
    }
    target_021defd8(home);
    ShowControlWithParams(&home->fade, COMIC_FADE_IN, COMIC_FADE_FRAMES, 1, 1U);
    *(Copy2 *)&home->fade.done = gNoCallback;
}
