/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTitlePanelMainBg0 ov000_021e1058_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTitlePanelSubBg0 ov000_021e10c4_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTitlePanelMainBg1 ov000_021e1130_usa_m2c_tables_sweep_sp2p4_array5
#define LoadTitlePanelSubBg1 ov000_021e119c_usa_m2c_tables_sweep_sp2p4_array5
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define LoadTitlePalette target_021e1d7c
#define gBgLayers target_021a0ad0
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

int QueueCanvasToVram();
int LoadTileResourceAt();
/* Per panel: the image (data_ov000_021e1ee8) and the palette file
 * (data_ov000_021e1f84) it uses; the tilemap is the panel's own. */
extern u32 target_021e1ee8[];
extern u32 target_021e1f84[];
void LoadTitlePalette();

/* Shows title panel `panel` on main BG0: its palette, its image and its
 * tilemap. */
void LoadTitlePanelMainBg0(TitleScreen *title, s32 panel) {
    LoadTitlePalette(title, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, target_021e1f84[panel]);
    QueueCanvasToVram(&title->images[target_021e1ee8[panel]], GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
    LoadTileResourceAt(&gBgLayers[0], 0, &title->tilemaps[panel]);
}

/* The same on sub BG0. */
void LoadTitlePanelSubBg0(TitleScreen *title, s32 panel) {
    LoadTitlePalette(title, GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021e1f84[panel]);
    QueueCanvasToVram(&title->images[target_021e1ee8[panel]], GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
    LoadTileResourceAt(&gSubBg0, 0, &title->tilemaps[panel]);
}

/* The same on main BG1. */
void LoadTitlePanelMainBg1(TitleScreen *title, s32 panel) {
    LoadTitlePalette(title, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, target_021e1f84[panel]);
    QueueCanvasToVram(&title->images[target_021e1ee8[panel]], GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    LoadTileResourceAt(&gMainBg1, 0, &title->tilemaps[panel]);
}

/* The same on sub BG1. */
void LoadTitlePanelSubBg1(TitleScreen *title, s32 panel) {
    LoadTitlePalette(title, GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021e1f84[panel]);
    QueueCanvasToVram(&title->images[target_021e1ee8[panel]], GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    LoadTileResourceAt(&gSubBg1, 0, &title->tilemaps[panel]);
}
