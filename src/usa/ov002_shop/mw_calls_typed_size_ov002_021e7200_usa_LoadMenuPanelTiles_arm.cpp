/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBoothOptionLogo ov002_021e7200_usa_LoadMenuPanelTiles
#define gShopBoothFirstLogo target_021ed3ac
#define CopyTilemapRectangle target_0200906c
#define FillTileGrid_02009718 target_02009718
#define LoadPaletteData target_02007a08
#define GetPaletteIndexForTarget target_02007eb0
#define gBgLayers target_021a0ad0
#define gPalettes target_021a0a6c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
/* data_ov002_021ed3ac {0, 3, 6, 8}: the first logo of each booth in
 * ShopLogo (three options for G and R, two for M, one for I). */
extern const int gShopBoothFirstLogo[];
void CopyTilemapRectangle(BgLayer *, int, int, int, int, BgLayer *, int, int),
    FillTileGrid_02009718(BgLayer *, int),
    LoadPaletteData(PaletteBuffer *, int, unsigned short *, int, int);
int GetPaletteIndexForTarget(int);
}

/* Shows the logo of a booth's option on sub BG1 (AnimateMenuSlotTransition
 * and InitializeMenuSlotDisplay): copies the logo's 16 x 14 tiles from
 * logoTilemap (ShopLogo.NSCR, 14 rows a logo) to (8, 5), sets the BG's
 * tile grid and loads the logo's 16 colours (ShopBLogo.NCLR row `logo`)
 * into palette 5 of the sub BG palette (VRAM target 36 =
 * GRAPHICS_SUB_ENGINE | GRAPHICS_BG). */
extern "C" void ShowBoothOptionLogo(ShopScene *scene, int booth, int option) {
  int logo = option + gShopBoothFirstLogo[booth];
  BgLayer *layer = &gBgLayers[5];
  CopyTilemapRectangle(layer, 8, 5, 16, 14, &scene->logoTilemap, 0, logo * 14);
  FillTileGrid_02009718(layer, 5);
  LoadPaletteData(&gPalettes[GetPaletteIndexForTarget(36)], 160, scene->logoPalette.colors,
                  logo << 5, 32);
}
