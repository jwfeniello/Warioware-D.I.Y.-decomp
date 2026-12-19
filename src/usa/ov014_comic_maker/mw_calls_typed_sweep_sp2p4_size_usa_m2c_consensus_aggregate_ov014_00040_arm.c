/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenComicPanelPainter ov014_021e15e4_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define gGraphicsEditFrame target_021a2c88
#define gNoCallback target_020bfc00
#define gGraphicsEditTarget target_021a2c94
#define StartComicPanel target_021e2378
#define RequestSceneMode target_02002298
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

extern SceneCallback gNoCallback;
extern s32 target_0219f010;
extern s32 gComicHomeTab;
extern s32 gComicSelectedPanel;
extern s32 gGraphicsEditFrame;
extern s32 gGraphicsEditTarget;
s32 StartComicPanel(ComicHome *home, s32 panel);
void RequestSceneMode(void *manager, s32 mode);
void StartDisplayFade(void *control, s32 mode, s32 frames, s32, u8);

/* After the fade of Draw or Edit (COMIC_CB_PAINT_PANEL). On the panels
 * tab: opens the paint screen on the chosen panel (GRAPHICS_EDIT_COMIC_PANEL, which is a comic panel; the
 * graphics editor reads the panel from gGraphicsEditFrame) and starts the
 * panel if it is unused. On the title tab it only fades back in. */
void OpenComicPanelPainter(ComicHome *home) {
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 0;
    if (gComicHomeTab == COMIC_TAB_PANELS) {
        RequestSceneMode(home->base.manager, COMIC_MODE_PAINT);
        gGraphicsEditTarget = 2; /* GRAPHICS_EDIT_COMIC_PANEL */
        gGraphicsEditFrame = gComicSelectedPanel;
        StartComicPanel(home, gComicSelectedPanel);
        return;
    }
    StartDisplayFade(&home->fade, COMIC_FADE_IN, COMIC_FADE_FRAMES, 1, 1U);
    home->fade.done = gNoCallback;
}
