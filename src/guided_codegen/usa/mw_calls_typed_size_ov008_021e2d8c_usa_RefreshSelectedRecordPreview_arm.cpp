/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMakerGameThumbnail ov008_021e2d8c_usa_RefreshSelectedRecordPreview
#define FillTilemapRange target_02008e20
#define IsValidArchiveHeader target_0202da58
#define InitPreviewDescriptor target_02016854
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern BgLayer target_021a0b5c;     /* gBgLayers[7], sub BG3 */
int IsValidArchiveHeader(u8 *);
void InitPreviewDescriptor(MakerMaticPreview *, u8 *, int, int),
    DrawTileGraphicToLayers(MakerMaticPreview *, int, int, int, int, int, int),
    DrawTiledWindow(BgLayer *, int, int, int, int, BgLayer *), FillTilemapRange(BgLayer *, int);
}
/* The thumbnail's place on the sub screen, in tiles, and its frame. */
#define THUMBNAIL_X 4
#define THUMBNAIL_Y 4
#define FRAME_X 3
#define FRAME_Y 3
#define FRAME_WIDTH 26
#define FRAME_HEIGHT 18

/* Shows the chosen slot's game on the sub screen: its thumbnail at
 * (4, 4) in a StudioCanvas frame when the slot holds a game, otherwise
 * clears sub BG0 and BG3. Records and comics show nothing here. */
extern "C" void ShowMakerGameThumbnail(MakerMatic *scene) {
  if (IsValidArchiveHeader(scene->slotData[gMakerMaticSlot])) {
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
      InitPreviewDescriptor(&scene->preview, (u8 *)scene->thumbnails + gMakerMaticSlot * sizeof(CanvasSurface),
                            MAKERMATIC_PREVIEW_MODE, 1);
      DrawTileGraphicToLayers(&scene->preview, THUMBNAIL_X, THUMBNAIL_Y, 0, 1, 0, 0);
      DrawTiledWindow(&gSubBg0, FRAME_X, FRAME_Y, FRAME_WIDTH, FRAME_HEIGHT, &scene->canvasFrame);
      break;
    case MAKERMATIC_KIND_RECORD:
      break;
    case MAKERMATIC_KIND_COMIC:
      break;
    }
  } else {
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
      FillTilemapRange(&gSubBg0, 0);
      FillTilemapRange(&target_021a0b5c, 0);
      break;
    case MAKERMATIC_KIND_RECORD:
      break;
    case MAKERMATIC_KIND_COMIC:
      break;
    }
  }
}
