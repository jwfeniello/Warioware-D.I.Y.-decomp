/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTitlePanelMainBg0 ov000_021e1058_usa_linear_blocks
#define LoadTileResourceAt target_02008fac
#define QueueCanvasToVram target_01ff87cc
#define LoadTitlePalette target_021e1d7c
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 LoadTileResourceAt(s32, s32, s32);
/* Per panel: the image (data_ov000_021e1ee8) and the palette file
 * (data_ov000_021e1f84) it uses; the tilemap is the panel's own. */
extern u8 target_021e1ee8[];
extern u8 target_021e1f84[];
extern void QueueCanvasToVram(void *, s32, s32);
extern void LoadTitlePalette(void *, s32, s32);

/* Shows title panel `panel` on main BG0: loads its palette
 * (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG), queues its image to main BG0's characters
 * (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0) and loads its tilemap into the layer. */
void LoadTitlePanelMainBg0(TitleScreen * title, s32 panel) {
    /* The tables are read as words at byte offsets, as in the matched code. */
    u32 palette = *(u32 *)((((u32)target_021e1f84) + (panel << 2)));
    LoadTitlePalette((void *)(((u32)title)), 0x14u, palette);
    u32 image = *(u32 *)((((u32)target_021e1ee8) + (panel << 2)));
    QueueCanvasToVram(&title->images[image], 0x14u, 0);
    LoadTileResourceAt(((u32)gBgLayers), 0, (u32)&title->tilemaps[panel]);
}
