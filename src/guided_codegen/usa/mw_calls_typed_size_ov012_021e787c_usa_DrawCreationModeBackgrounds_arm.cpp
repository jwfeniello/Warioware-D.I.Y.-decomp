/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCreationModeBackgrounds ov012_021e787c_usa_DrawCreationModeBackgrounds
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define gMainBg1 target_021a0ae4
#define HasBackgroundPixels target_02030914
#define IsGameSongPatternUsed target_020309f4
#define LoadTileResourceAt target_02008fac
#define LoadTwoResources target_0200136c
#define ConstructSceneControlBase target_02008c18
#define CopyTilemap target_02008fe0
#define DestructImageBufferC target_02008c44
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gBgLayers[], gMainBg1[], target_021a0af8[],
    target_021a0b0c[], target_021a0b20[], target_021a0b48[], target_021a0b5c[],
    target_021ef1d0[], target_021ef35c[], target_021ef21c[], target_021ef22c[],
    gSaveManagerHigh[];
extern int target_021a2ca8, target_021a2ca4, target_021a2bd4;
int HasBackgroundPixels(u8 *), IsGameSongPatternUsed(u8 *, int);
void FillTilemapRange(u8 *, int), LoadTileResourceAt(u8 *, int, u8 *),
    LoadTwoResources(u8 *), DrawTileGraphicToLayers(u8 *, int, int, int, int, int, int),
    DrawTiledWindow(u8 *, int, int, int, int, u8 *),
    LoadScreenTilemap(u8 *, u8 *, int, int), ConstructSceneControlBase(u8 *),
    CopyTilemap(u8 *, int, int, u8 *), DestructImageBufferC(u8 *);
}

extern "C" void DrawCreationModeBackgrounds(u8 *scene) {
  FillTilemapRange(target_021a0af8, 0);
  FillTilemapRange(target_021a0b0c, 0);
  u8 *layer = gBgLayers + 80;
  FillTilemapRange(gMainBg1, 0);
  FillTilemapRange(layer, 0);
  FillTilemapRange(target_021a0b48, 0);
  FillTilemapRange(target_021a0b5c, 0);
  LoadTileResourceAt(gBgLayers, 0,
                  scene + 0x2780 + *(short *)(scene + 0x296a) * 20);
  LoadTwoResources(target_021ef1d0);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    if (!target_021a2ca8 &&
        HasBackgroundPixels(*(u8 **)(gSaveManagerHigh + 0xb2c))) {
      DrawTileGraphicToLayers(scene + 0x1e82c, 4, 4, 0, 1, 0, 0);
      DrawTiledWindow(layer, 3, 3, 26, 18, scene + 0x2730);
    }
    break;
  case 1:
    if (!IsGameSongPatternUsed(*(u8 **)(gSaveManagerHigh + 0xb2c), 0))
      FillTilemapRange(layer, 0);
    else
      LoadScreenTilemap(layer, target_021ef35c, 0, 0);
    break;
  case 2:
    DrawTileGraphicToLayers(scene + 0x1e82c, 4, 4, target_021a2ca4 != 0, 1, 0, 0);
    DrawTiledWindow(layer, 3, 3, 26, 18, scene + 0x2730);
    break;
  case 3:
    if (target_021a2bd4 == 1) {
      LoadScreenTilemap(layer, target_021ef21c, 0, 0);
      u8 map[20];
      ConstructSceneControlBase(map);
      LoadScreenTilemap(map, target_021ef22c, 0, 0);
      CopyTilemap(target_021a0b48, 4, 4, map);
      DestructImageBufferC(map);
    }
    break;
  }
}
