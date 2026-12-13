/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadComicHomeTabBackground ov014_021e1994_usa_m2c_sweep_sp2p4_byte_s
#define gScreens target_020c94f4
#define LoadTileResourceAt target_02008fac
#define DrawComicPanelPreview target_021e1e3c
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;

void LoadTileResourceAt(BgLayer *layer, s32, void *tilemap);
void DrawComicPanelPreview(ComicHome *home);
extern s32 gComicHomeTab;

/* The sub screen's BG0 and BG3, where the panels tab shows the large
 * panel. */
#define PREVIEW_LAYERS (SCREEN_LAYER_BG0 | SCREEN_LAYER_BG3)

/* Loads the tab's background into main BG0 and, on the panels tab, draws
 * the chosen panel large and shows the sub screen layers it is on; the
 * title tab hides them. */
void LoadComicHomeTabBackground(ComicHome *home) {
    LoadTileResourceAt(gBgLayers, 0, home->tabBackgrounds[gComicHomeTab]);
    switch (gComicHomeTab) {
    case COMIC_TAB_TITLE:
        gScreens[SCREEN_SUB].layers = gScreens[SCREEN_SUB].layers & ~PREVIEW_LAYERS;
        return;
    case COMIC_TAB_PANELS:
        DrawComicPanelPreview(home);
        gScreens[SCREEN_SUB].layers = gScreens[SCREEN_SUB].layers | PREVIEW_LAYERS;
        return;
    }
}
