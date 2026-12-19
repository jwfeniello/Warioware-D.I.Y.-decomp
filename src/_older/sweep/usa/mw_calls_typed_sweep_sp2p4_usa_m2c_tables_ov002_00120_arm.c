/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRackTilemap ov002_021e74ac_usa_m2c_tables_sweep_sp2p4_array1
#define LoadRackTilemap_data_021ed34c target_021ed34c
#define str_Menu_Shop_ov002 target_021f2414
#define SetRomDirectory target_0200136c
#define ReleaseTilemapCells target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* LoadRackTilemap_data_021ed34c: the rack tilemaps, ShopRackO0, ShopRackD, ShopRackO1
 * and ShopRackM.NSCR; str_Menu_Shop_ov002: "Menu/Shop". */
/* Declared without prototypes, as the matched code was compiled. */
M2C_UNK SetRomDirectory();
M2C_UNK ReleaseTilemapCells();
M2C_UNK LoadScreenTilemap();
extern M2C_UNK LoadRackTilemap_data_021ed34c;
extern M2C_UNK str_Menu_Shop_ov002;
extern s32 gShopKind;

/* Loads the rack tilemap of `option` (gShopOption, 0-3) into rackTilemap;
 * option 1 in the comic booth (gShopKind 2) uses ShopRackM instead. Other
 * values load nothing. */
void LoadRackTilemap(ShopScene *scene, s32 option) {
    s32 rack;

    rack = option;
    SetRomDirectory(&str_Menu_Shop_ov002);
    if ((rack == 1) && (gShopKind == 2)) {
        rack = 3;
    }
    if (rack < 0) {
        return;
    }
    if (rack >= 4) {
        return;
    }
    ReleaseTilemapCells(&scene->rackTilemap);
    /* Byte offset into the table, as the matched code was compiled. */
    LoadScreenTilemap(&scene->rackTilemap, *(u32 *)((u8 *)&LoadRackTilemap_data_021ed34c + ((rack * 4))), 0, 0);
}
