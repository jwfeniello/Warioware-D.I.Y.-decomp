/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCreationModeBackgrounds ov012_021e787c_usa_DrawCreationModeBackgrounds
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define MapTileLayerToBg target_020169b0
#define DrawTiledWindow target_0200910c
#define gSubBg3 target_021a0b5c
#define str_Menu_GTH target_021ef1d0
#define str_GTHS1_NSCR target_021ef35c
#define str_GTHCanvas1_NSCR target_021ef21c
#define str_GTHBack0_NSCR target_021ef22c
#define HasBackgroundPixels target_02030914
#define IsGameSongPatternUsed target_020309f4
#define CopyWholeTilemap target_02008fac
#define SetRomDirectory target_0200136c
#define ConstructTilemap target_02008c18
#define CopyTilemap target_02008fe0
#define DestructTilemap target_02008c44
#define gMainBg1 target_021a0ae4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
/* Main BG3 and sub BG3 (gBgLayers[3] and [7]), linked as symbols of
 * their own. */
extern BgLayer target_021a0b0c, gSubBg3;
extern u8 str_Menu_GTH[];  /* "Menu/GTH", the hub's directory */
extern u8 str_GTHS1_NSCR[];  /* "GTHS1.NSCR": the song's frame */
extern u8 str_GTHCanvas1_NSCR[];  /* "GTHCanvas1.NSCR": the length's frame */
extern u8 str_GTHBack0_NSCR[];  /* "GTHBack0.NSCR" */
extern u8 gSaveManagerHigh[];
extern int gMakerArtItem, gMakerAssemblyItem, gMakerInfoItem;
int HasBackgroundPixels(u8 *game), IsGameSongPatternUsed(u8 *game, int pattern);
void FillTilemapRange(BgLayer *layer, int), CopyWholeTilemap(BgLayer *layer, int, MakerTilemap *tiles),
    SetRomDirectory(u8 *directory),
    MapTileLayerToBg(MakerTileLayer *picture, int x, int y, int which, int, int, int),
    DrawTiledWindow(BgLayer *layer, int x, int y, int width, int height, MakerTilemap *tiles),
    LoadScreenTilemap(void *tiles, u8 *name, int, int), ConstructTilemap(MakerTilemap *tiles),
    CopyTilemap(BgLayer *layer, int x, int y, MakerTilemap *tiles), DestructTilemap(MakerTilemap *tiles);
}

/* The picture frame on sub BG0: tiles (3, 3) to (29, 21). */
#define FRAME_X 3
#define FRAME_Y 3
#define FRAME_WIDTH 26
#define FRAME_HEIGHT 18

/* Redraws the backgrounds of the tab shown: clears main BG1-BG3 and sub
 * BG0, BG2 and BG3, loads the tab's main BG0 tilemap, then on sub BG0
 * shows the background picture in its frame (art tab, background chosen
 * and drawn), the song's frame (music tab, song with notes), the
 * background or scene picture in its frame (assembly tab, by item) or the
 * length frames on sub BG0 and BG2 (info tab, length item). */
extern "C" void DrawCreationModeBackgrounds(MicrogameMaker *scene) {
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&target_021a0b0c, 0);
  BgLayer *subBg0 = &gBgLayers[4];
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(subBg0, 0);
  FillTilemapRange(&gSubBg2, 0);
  FillTilemapRange(&gSubBg3, 0);
  CopyWholeTilemap(gBgLayers, 0, &scene->tabTilemaps[scene->tabGroup.selected]);
  SetRomDirectory(str_Menu_GTH);
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
    if (!gMakerArtItem &&
        HasBackgroundPixels(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET))) {
      MapTileLayerToBg(&scene->previewLayer, 4, 4, 0, 1, 0, 0);
      DrawTiledWindow(subBg0, FRAME_X, FRAME_Y, FRAME_WIDTH, FRAME_HEIGHT, &scene->frameTiles);
    }
    break;
  case MAKER_TAB_MUSIC:
    if (!IsGameSongPatternUsed(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET), 0))
      FillTilemapRange(subBg0, 0);
    else
      LoadScreenTilemap(subBg0, str_GTHS1_NSCR, 0, 0);
    break;
  case MAKER_TAB_ASSEMBLY:
    MapTileLayerToBg(&scene->previewLayer, 4, 4, gMakerAssemblyItem != 0, 1, 0, 0);
    DrawTiledWindow(subBg0, FRAME_X, FRAME_Y, FRAME_WIDTH, FRAME_HEIGHT, &scene->frameTiles);
    break;
  case MAKER_TAB_INFO:
    if (gMakerInfoItem == MAKER_INFO_LENGTH) {
      LoadScreenTilemap(subBg0, str_GTHCanvas1_NSCR, 0, 0);
      MakerTilemap tiles;
      ConstructTilemap(&tiles);
      LoadScreenTilemap(&tiles, str_GTHBack0_NSCR, 0, 0);
      CopyTilemap(&gSubBg2, 4, 4, &tiles);
      DestructTilemap(&tiles);
    }
    break;
  }
}
