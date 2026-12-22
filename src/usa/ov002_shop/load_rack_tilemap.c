typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"

/* LoadRackTilemap_data_021ed34c: the rack tilemaps, ShopRackO0, ShopRackD, ShopRackO1
 * and ShopRackM.NSCR; str_Menu_Shop_ov002: "Menu/Shop". */
extern s32 LoadRackTilemap_data_021ed34c;
extern s32 str_Menu_Shop_ov002;
void SetRomDirectory(s32 *);
void ReleaseTilemapCells(void *);
void LoadScreenTilemap(void *, s32 *, s32, s32);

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
