/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillTilemapRange target_02008e20
#define DrawScaledTileMask target_01ff8f88
#define InitPreviewDescriptor target_02016854
#define gBgLayers target_021a0ad0
#define FillCanvas target_01ff8398
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define GetComicPanel target_02032274
#define IsComicPanelUsed target_021e2330
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;
/* gBgLayers[7], sub BG3 (data_021a0b5c). */
#define gSubBg3 target_021a0b5c
extern "C" {
extern BgLayer gSubBg3;
extern u8 *gSaveWriteRecord;
void FillTilemapRange(BgLayer *, int), FillCanvas(CanvasSurface *, int),
    DrawScaledTileMask(CanvasSurface *, u8 *, int, int, int),
    InitPreviewDescriptor(ComicPreviewView *, CanvasSurface *, int, int), GetSpriteTileOffsetForEngine(ComicPreviewView *),
    DrawTileGraphicToLayers(ComicPreviewView *, int, int, int, int, int, int),
    DrawTiledWindow(BgLayer *, int, int, int, int, u8 *);
u8 *GetComicPanel(u8 *, int);
int IsComicPanelUsed(ComicHome *, u8 *, int);
}

/* Arguments of the drawing calls whose meaning is not known. */
#define PREVIEW_MASK_ARGS 1, 1         /* DrawScaledTileMask, after the colour */
#define PREVIEW_DESCRIPTOR_ARGS 39, 2  /* InitPreviewDescriptor */

/* Draws the shown panel of the shown comic large on the sub screen
 * (proposed DrawComicPanelPreview): clears sub BG3 and BG0; for a used
 * panel draws it into the preview image in colour COMIC_PREVIEW_COLOR,
 * places that on BG0 at tile (4, 4) and frames it. The comic is read
 * through a pointer to gSaveWriteRecord: reading the global twice
 * compiles differently. */
extern "C" void ov014_021e1e3c_usa_DrawSelectedRecordPreview(ComicHome *home) {
  BgLayer *other = &gSubBg3;
  BgLayer *layer = &gBgLayers[4]; /* sub BG0 */
  FillTilemapRange(other, 0);
  FillTilemapRange(layer, 0);
  u8 **record = &gSaveWriteRecord;
  u8 *comic = *record;
  int panel = home->shownPanel;
  if (IsComicPanelUsed(home, comic, panel)) {
    FillCanvas(&home->preview, 0);
    DrawScaledTileMask(&home->preview, GetComicPanel(*record, home->shownPanel),
                    COMIC_PREVIEW_COLOR, PREVIEW_MASK_ARGS);
    InitPreviewDescriptor(&home->previewView, &home->preview, PREVIEW_DESCRIPTOR_ARGS);
    home->previewView.image = &home->preview;
    GetSpriteTileOffsetForEngine(&home->previewView);
    DrawTileGraphicToLayers(&home->previewView, COMIC_PREVIEW_X, COMIC_PREVIEW_Y, 0, 1, 0, 0);
    DrawTiledWindow(layer, COMIC_PREVIEW_FRAME_X, COMIC_PREVIEW_FRAME_Y, COMIC_PREVIEW_FRAME_WIDTH,
                    COMIC_PREVIEW_FRAME_HEIGHT, home->previewFrame);
  }
}
