/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRackTilemap ov002_021e74ac_usa_m2c_tables_sweep_sp2p4_array1
#define LoadTwoResources target_0200136c
#define ReleaseTileBuffer target_02008dec
#define LoadScreenTilemap target_02009380
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/shop.h"

/* target_021ed34c: the rack tilemaps, ShopRackO0, ShopRackD, ShopRackO1
 * and ShopRackM.NSCR; target_021f2414: "Menu/Shop". */
/* Declared without prototypes, as the matched code was compiled. */
M2C_UNK LoadTwoResources();
M2C_UNK ReleaseTileBuffer();
M2C_UNK LoadScreenTilemap();
extern M2C_UNK target_021ed34c;
extern M2C_UNK target_021f2414;
extern s32 gShopKind;

/* Loads the rack tilemap of `option` (gShopOption, 0-3) into rackTilemap;
 * option 1 in the comic booth (gShopKind 2) uses ShopRackM instead. Other
 * values load nothing. */
void LoadRackTilemap(ShopScene *scene, s32 option) {
    s32 rack;

    rack = option;
    LoadTwoResources(&target_021f2414);
    if ((rack == 1) && (gShopKind == 2)) {
        rack = 3;
    }
    if (rack < 0) {
        return;
    }
    if (rack >= 4) {
        return;
    }
    ReleaseTileBuffer(&scene->rackTilemap);
    /* Byte offset into the table, as the matched code was compiled. */
    LoadScreenTilemap(&scene->rackTilemap, *(u32 *)((u8 *)&target_021ed34c + ((rack * 4))), 0, 0);
}
