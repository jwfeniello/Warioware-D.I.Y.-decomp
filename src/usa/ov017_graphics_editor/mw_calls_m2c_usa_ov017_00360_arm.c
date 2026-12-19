/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFrameSizePickerTilemap_021fe378 ov017_021fe378_usa_m2c
#define gBgLayers target_021a0ad0
#define SetRomDirectory target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define DrawNumber target_02037970
#define ClearTopScreenTilemap target_02038c68
#define gSaveManagerHigh target_021cad24
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetRomDirectory();
void FillTilemapRange();
void LoadScreenTilemap();
void DrawNumber();
void ClearTopScreenTilemap();
extern u8 gBgLayers[];
extern u8 target_021a0b0c[];
extern GraphicsAppState gSaveManagerHigh;
extern u8 target_02206ca4[];  /* Menu/GTO */
extern u8 target_02206de4[];  /* GTOE0.NSCR */
u32 GetFreeObjectTileCount();

/* Loads the frame size picker's top screen tilemap and draws the number of
 * free object tiles on it. */
void DrawFrameSizePickerTilemap_021fe378(GraphicsObjectMenu *menu) {
    SetRomDirectory(target_02206ca4);
    LoadScreenTilemap(gBgLayers, target_02206de4, 0, 0);
    FillTilemapRange(target_021a0b0c, 0);
    DrawNumber(gBgLayers, 0x17, 6, GetFreeObjectTileCount(gSaveManagerHigh.game), 3, 0xF);
    ClearTopScreenTilemap(menu);
}
