/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFrameSizePickerTilemap_021fe378 ov017_021fe378_usa_m2c
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define DrawNumber target_02037970
#define ClearTopScreenTilemap target_02038c68
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

void LoadTwoResources();
void FillTilemapRange();
void LoadScreenTilemap();
void DrawNumber();
void ClearTopScreenTilemap();
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern GraphicsAppState target_021cad24;
extern M2C_UNK target_02206ca4;
extern M2C_UNK target_02206de4;
u32 GetFreeObjectTileCount();

/* Loads the frame size picker's top screen tilemap and draws the number of
 * free object tiles on it. */
void DrawFrameSizePickerTilemap_021fe378(GraphicsObjectMenu *menu) {
    LoadTwoResources(&target_02206ca4);
    LoadScreenTilemap(&target_021a0ad0, &target_02206de4, 0, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    DrawNumber(&target_021a0ad0, 0x17, 6, GetFreeObjectTileCount(target_021cad24.game), 3, 0xF);
    ClearTopScreenTilemap(menu);
}
