/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadViewBackgrounds ov002_021e69a8_usa_LoadMenuScreenBackgrounds
#define LoadScreenTilemap target_02009380
#define LoadBackgroundDefault target_02007f08
#define QueueCanvasToVram target_01ff87cc
#define LoadCharacterGraphicsFile target_020088e0
#define FillTilemapRange target_02008e20
#define InitAndSetField40 target_020176ac
#define gBgLayers target_021a0ad0
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define FillTilemapSequence target_02009770
#define GetBackgroundLayerIndex target_02009c9c
#define gFont target_021a0a38
#define gPalettes target_021a0a6c
#define LoadTwoResources target_0200136c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define DrawTextToBackgroundLayer target_02016fe4
#define LoadMenuBackgroundResources target_02040bd0
#define LoadMenuScreenResource target_02040c04
/* NAMES END */
/* ShopScene.flags2 as bit fields: bit 3 is SHOP_FLAG2_LAST_STAGES
 * (wwdiy/shop.h, which this source does not include: it passes the scene
 * and the tables as integers). */
struct Flags {
  unsigned char low : 3, lastStages : 1, high : 4;
};
/* Resource names of ov002 (directory "Menu/Shop"). */
#define gShopDirectory target_021f2414        /* "Menu/Shop" */
#define gShopHomePalette target_021f2420      /* "ShopBHome.NCLR" */
#define gShopMonitorLarge target_021f257c     /* "ShopMonitorL0.NSCR" */
#define gShopHomeBack target_021f2590         /* "ShopHBack.NSCR" */
#define gShopBlind target_021f25a0            /* "ShopBlind.NSCR" */
#define gShopBoothTopPalette target_021f25b0  /* "ShopBBackT.NCLR" */
#define gShopPlateGraphics target_021f25c0    /* "ShopBPlateG.NCGR.P" */
#define gShopHomeSelect target_021f25d4       /* "ShopHSelect.NSCR" */
#define gShopShelfPalette target_021f25e8     /* "ShopBShelf.NCLR" */
#define gShopShelfGraphics target_021f25f8    /* "ShopBShelf.NCGR.P" */
#define gShopFrame target_021f260c            /* "ShopFrame.NSCR" */
#define gShopBoardPalette target_021f261c     /* "ShopBBoard.NCLR" */
#define gShopBoard target_021f262c            /* "ShopBoard.NSCR" */
#define gShopPlayPalette target_021f263c      /* "ShopBPlay.NCLR" */
#define gShopPlayGraphics target_021f264c     /* "ShopBPlayG.NCGR.P" */
#define gShopMonitorBack target_021f2660      /* "ShopMonitorBack.NSCR" */
#define gShopMonitorSmall target_021f2678     /* "ShopMonitorS0.NSCR" */
/* Per-booth name tables (G, R, M, I): data_ov002_021ed30c the shelf
 * backs' graphics (ShopBBack{G,R,M}.NCGR.P, ShopBBoard.NCGR.P),
 * data_ov002_021ed32c their tilemaps (ShopBack{G,R,M}.NSCR,
 * ShopBoardBack.NSCR), data_ov002_021ed35c the booths' top tilemaps
 * (ShopBackT{G,R,M,I}.NSCR). Some entries are read through
 * data_ov002_021ed24c at a byte offset, as the matched code was compiled:
 * + 0xCC = 021ed30c[3], + 0xEC = 021ed32c[3], + 0x110 = 021ed35c[0],
 * + 0x11C = 021ed35c[3]. */
#define gShopBoothBackGraphics target_021ed30c
#define gShopBoothBackTilemaps target_021ed32c
#define gShopBoothTopTilemaps target_021ed35c
#define gShopBooth target_021a2bdc               /* as in wwdiy/shop.h */
extern "C" {
extern int gShopBooth;
extern unsigned target_021ed24c[];
extern char gFont[], gPalettes[], gBgLayers[],
    gShopBoothBackGraphics[], gShopBoothBackTilemaps[], gShopBoothTopTilemaps[],
    gShopDirectory[], gShopHomePalette[], gShopMonitorLarge[], gShopHomeBack[],
    gShopBlind[], gShopBoothTopPalette[], gShopPlateGraphics[], gShopHomeSelect[],
    gShopShelfPalette[], gShopShelfGraphics[], gShopFrame[], gShopBoardPalette[],
    gShopBoard[], gShopPlayPalette[], gShopPlayGraphics[], gShopMonitorBack[],
    gShopMonitorSmall[];
void QueueCanvasToVram(unsigned, unsigned, unsigned);
void QueueCanvasToVramDmaCopy(unsigned, unsigned, unsigned, unsigned, unsigned);
void LoadTwoResources(unsigned);
void LoadBackgroundDefault(unsigned, unsigned, unsigned, unsigned);
void LoadBackgroundGraphicsFromHeader(unsigned);
void DmaCopyGraphicsTiles_020084d0(unsigned, unsigned, unsigned);
void LoadCharacterGraphicsFile(unsigned, unsigned, unsigned, unsigned);
void FillTilemapRange(unsigned, unsigned);
void LoadTileResourceAt(unsigned, unsigned, unsigned);
void LoadScreenTilemap(unsigned, const void *, unsigned, unsigned);
void FillTilemapSequence(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
unsigned GetBackgroundLayerIndex(unsigned);
void DrawTextToBackgroundLayer(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
void InitAndSetField40(unsigned, unsigned);
void LoadMenuBackgroundResources(unsigned);
void LoadMenuScreenResource(unsigned);
}

/* Loads the backgrounds of `view` (enum ShopView; 5-6 the sales boards,
 * 7 the stages) from Menu/Shop: the sub screen's (palette target 0x24,
 * gBgLayers[4]-[7] at + 0x50..0x8C) when `subScreen` is set and the main
 * screen's (target 0x14, gBgLayers[0]-[3]) when `mainScreen` is set.
 * Sub screen: home (ShopHBack, and ShopBlind in view 0), a booth's top
 * (ShopBBackT{booth}, ShopBackT*), the item panel's resources on the
 * shelf, the plate graphics in view 7. Main screen: ShopHSelect in the
 * home views; the booth picture (boothImages, BG2 and BG3) and tilemap in
 * the booth views; ShopBShelf, the booth's shelf back and ShopFrame on the
 * shelf; ShopBoard in views 5 and 6; ShopBPlay with ShopMonitorBack and
 * ShopMonitorL0 (ShopMonitorS0 until stages 18-21 exist) in view 7. The
 * scene, the layers and the tables are passed as integers, as the matched
 * code was compiled; scene + 0x22E4 is SceneBase.helpText. */
extern "C" void LoadViewBackgrounds(unsigned scene,
                                                             unsigned view,
                                                             int subScreen,
                                                             int mainScreen) {
  unsigned title;

  LoadTwoResources(((unsigned)gShopDirectory));
  unsigned palettes = (unsigned)gPalettes;
  unsigned layers = (unsigned)gBgLayers;
  if (subScreen != 0) {
    switch (view) {

    case 0:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)gShopHomePalette), 0);
      QueueCanvasToVram(scene + 0x2638, 0x24, 0); /* homeImage */
      LoadScreenTilemap(layers + 0x50, gShopHomeBack, 0, 0);
      LoadScreenTilemap(layers + 0x64, gShopBlind, 0, 0);
      FillTilemapRange(layers + 0x8C, 0U);
      FillTilemapSequence(layers + 0x8C, 5U, 4, 0xD001U, 0x17U, 0x11U);
      break;
    case 1:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)gShopHomePalette), 0);
      QueueCanvasToVram(scene + 0x2638, 0x24, 0);
      LoadScreenTilemap(layers + 0x50, gShopHomeBack, 0, 0);
      break;
    case 2:
    case 3:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)gShopBoothTopPalette), 0);
      /* boothTopImages[gShopBooth], logoImage */
      QueueCanvasToVram(((gShopBooth * 0x28) + (scene + 0x24F8)), 0x24, 0);
      QueueCanvasToVram(scene + 0x2660, 0x25, 0);
      LoadScreenTilemap(
          layers + 0x50, (const void *)(*(unsigned *)(((unsigned)gShopBoothTopTilemaps) + (gShopBooth * 4))), 0,
          0);
      FillTilemapRange(layers + 0x64, 0U);
      break;
    case 4:
    case 5:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)gShopBoothTopPalette), 0);
      QueueCanvasToVram(((gShopBooth * 0x28) + (scene + 0x24F8)), 0x24, 0);
      LoadScreenTilemap(
          layers + 0x50, (const void *)(*(unsigned *)(((unsigned)gShopBoothTopTilemaps) + (gShopBooth * 4))), 0,
          0);
      LoadMenuBackgroundResources(scene + 0x12854); /* itemPanel */
      LoadMenuScreenResource(scene + 0x12854);
      break;
    case 6:
      /* ShopBackTI.NSCR */
      LoadScreenTilemap(layers + 0x50, (const void *)(target_021ed24c[0x11C / 4]), 0,
                      0);
      break;
    case 7:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)gShopBoothTopPalette), 0);
      QueueCanvasToVram(scene + 0x24F8, 0x24, 0); /* boothTopImages[0] */
      LoadCharacterGraphicsFile(0x25, ((unsigned)gShopPlateGraphics), 0, 1);
      /* ShopBackTG.NSCR */
      LoadScreenTilemap(layers + 0x50, (const void *)(target_021ed24c[0x110 / 4]), 0,
                      0);
      break;
    }
  }
  if (mainScreen != 0) {
    switch (view) {

    case 0:
    case 1:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopHomePalette), 0);
      QueueCanvasToVram(scene + 0x2638, 0x14, 0);
      LoadScreenTilemap(layers, gShopHomeSelect, 0, 0);
      FillTilemapRange(layers + 0x28, 0U);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 2:
    case 3:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopHomePalette), 0);
      QueueCanvasToVram(scene + 0x2638, 0x14, 0);
      /* boothImages[gShopBooth] to main BG3 and BG2 */
      QueueCanvasToVramDmaCopy(((gShopBooth * 0x28) + (scene + 0x2598)), 0x17, 0, 0,
                      0x4000);
      QueueCanvasToVramDmaCopy(((gShopBooth * 0x28) + (scene + 0x2598)), 0x16, 0, 0,
                      0x4000);
      LoadScreenTilemap(layers, gShopHomeSelect, 0, 0);
      /* boothTilemaps[gShopBooth] into BG3, then BG3 into BG2 */
      LoadTileResourceAt(layers + 0x3C, 0,
                      ((gShopBooth * 0x14) + (scene + 0x26B0)));
      LoadTileResourceAt(layers + 0x28, 0, layers + 0x3C);
      /* BgLayer.visible of BG3 and BG2 */
      *(unsigned char *)((((GetBackgroundLayerIndex(0x17) * 0x14) + layers)) + 0x10) =
          1;
      *(unsigned char *)((((GetBackgroundLayerIndex(0x16) * 0x14) + layers)) + 0x10) =
          1;
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 4:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopShelfPalette), 0);
      LoadCharacterGraphicsFile(
          0x14,
          *(unsigned *)(((unsigned)gShopBoothBackGraphics) + (gShopBooth * 4)), 0,
          1);
      LoadCharacterGraphicsFile(0x17, ((unsigned)gShopShelfGraphics), 0, 1);
      LoadScreenTilemap(layers + 0x3C, gShopFrame, 0, 0);
      LoadScreenTilemap(
          layers, (const void *)(*(unsigned *)(((unsigned)gShopBoothBackTilemaps) + (gShopBooth * 4))), 0,
          0);
      return;
    case 5:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopBoardPalette), 0);
      DmaCopyGraphicsTiles_020084d0(0x17, 0, 0x8000);
      /* ShopBBoard.NCGR.P, ShopBoardBack.NSCR */
      LoadCharacterGraphicsFile(0x14, target_021ed24c[0xCC / 4],
                      0, 1);
      LoadScreenTilemap(
          layers, (const void *)(target_021ed24c[0xEC / 4]), 0, 0);
      LoadScreenTilemap(layers + 0x28, gShopBoard, 0, 0);
      LoadScreenTilemap(layers + 0x3C, gShopBoard, 0, 0);
      FillTilemapRange(layers + 0x3C, 0U);
      FillTilemapSequence(layers + 0x3C, 8U, 4, 0xD001U, 0x17U, 0x11U);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 6:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopBoardPalette), 0);
      LoadCharacterGraphicsFile(0x14, target_021ed24c[0xCC / 4],
                      0, 1);
      LoadScreenTilemap(
          layers, (const void *)(target_021ed24c[0xEC / 4]), 0, 0);
      LoadScreenTilemap(layers + 0x28, gShopFrame, 0, 0);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 7:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)gShopPlayPalette), 0);
      LoadCharacterGraphicsFile(0x14, ((unsigned)gShopPlayGraphics), 0, 1);
      LoadBackgroundGraphicsFromHeader(0x17);
      LoadScreenTilemap(layers, gShopMonitorBack, 0, 0);
      if (((Flags *)(scene + 0x2dc53))->lastStages != 0) {
        title = ((unsigned)gShopMonitorLarge);
      } else {
        title = ((unsigned)gShopMonitorSmall);
      }
      LoadScreenTilemap(layers + 0x28, (const void *)(title), 0, 0);
      FillTilemapRange(layers + 0x3C, 0U);
      DrawTextToBackgroundLayer(scene + 0x22E4, 0x17, 1, ((unsigned)gFont), 2,
                      0x15);
      break;
    }
  }
}