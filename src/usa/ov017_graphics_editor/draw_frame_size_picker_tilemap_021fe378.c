typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_graphics.h"

void SetRomDirectory();
void LoadScreenTilemap();
void DrawNumber();
void MapTitleTextToMainBg2();
extern u8 gBgLayers[];
extern u8 target_021a0b0c[];
extern GraphicsAppState gSaveManagerHigh;
extern u8 gObjectMenuDirectory[];  /* Menu/GTO */
extern u8 str_GTOE0_NSCR[];  /* GTOE0.NSCR */
u32 GetFreeObjectTileCount();

/* Loads the frame size picker's top screen tilemap and draws the number of
 * free object tiles on it. */
void DrawFrameSizePickerTilemap_021fe378(GraphicsObjectMenu *menu) {
    SetRomDirectory(gObjectMenuDirectory);
    LoadScreenTilemap(gBgLayers, str_GTOE0_NSCR, 0, 0);
    FillTilemapRange(target_021a0b0c, 0);
    DrawNumber(gBgLayers, 0x17, 6, GetFreeObjectTileCount(gSaveManagerHigh.game), 3, 0xF);
    MapTitleTextToMainBg2(menu);
}
