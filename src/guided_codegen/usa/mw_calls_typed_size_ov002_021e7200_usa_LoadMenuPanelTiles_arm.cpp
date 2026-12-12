/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuPanelTiles ov002_021e7200_usa_LoadMenuPanelTiles
#define gBgLayers target_021a0ad0
#define gPalettes target_021a0a6c
#define CopyTilemapRectangle target_0200906c
#define FillTileGrid_02009718 target_02009718
#define LoadPaletteData target_02007a08
#define GetSpriteShapeSizeIndex target_02007eb0
#define gSubBg1 target_021a0b34
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern const int target_021ed3ac[];
extern u8 gBgLayers[], gSubBg1[], gPalettes[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    FillTileGrid_02009718(u8 *, int), LoadPaletteData(u8 *, int, u8 *, int, int);
int GetSpriteShapeSizeIndex(int);
}

extern "C" void LoadMenuPanelTiles(u8 *scene, int kind,
                                                      int item) {
  int tile = item + target_021ed3ac[kind];
  u8 *layer = gBgLayers + 100;
  CopyTilemapRectangle(layer, 8, 5, 16, 14, scene + 0x2700, 0, tile * 14);
  FillTileGrid_02009718(layer, 5);
  LoadPaletteData(gPalettes + GetSpriteShapeSizeIndex(36) * 12, 160,
                  *(u8 **)(scene + 0x2754), tile << 5, 32);
}
