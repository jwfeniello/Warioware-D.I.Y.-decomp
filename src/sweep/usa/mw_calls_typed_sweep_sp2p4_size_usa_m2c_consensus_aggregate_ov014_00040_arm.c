/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gGraphicsEditFrame target_021a2c88
#define gNoCallback target_020bfc00
#define gGraphicsEditTarget target_021a2c94
#define StartComicPanel target_021e2378
#define RequestSceneMode target_02002298
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern Copy2 gNoCallback;
extern M2C_UNK target_0219f010;
extern s32 gComicHomeTab;
extern s32 gComicSelectedPanel;
extern s32 gGraphicsEditFrame;
extern s32 gGraphicsEditTarget;
s32 StartComicPanel(ComicHome *home, s32 panel);
void RequestSceneMode(void *manager, s32 mode);
void ShowControlWithParams(void *control, s32 mode, s32 frames, s32, u8);

/* After the fade of Draw or Edit (COMIC_CB_PAINT_PANEL, proposed
 * OpenComicPanelPainter). On the panels tab: opens the paint screen on the
 * chosen panel (GRAPHICS_EDIT_COMIC_PANEL, which is a comic panel; the
 * graphics editor reads the panel from gGraphicsEditFrame) and starts the
 * panel if it is unused. On the title tab it only fades back in. */
void ov014_021e15e4_usa_m2c_consensus_sweep_sp2p4_aggregate_s(ComicHome *home) {
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
    if (gComicHomeTab == COMIC_TAB_PANELS) {
        RequestSceneMode(home->base.manager, COMIC_MODE_PAINT);
        gGraphicsEditTarget = 2; /* GRAPHICS_EDIT_COMIC_PANEL */
        gGraphicsEditFrame = gComicSelectedPanel;
        StartComicPanel(home, gComicSelectedPanel);
        return;
    }
    ShowControlWithParams(&home->fade, COMIC_FADE_IN, COMIC_FADE_FRAMES, 1, 1U);
    *(Copy2 *)&home->fade.done = gNoCallback;
}
