#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
typedef unsigned char u8;
extern "C" {
void MapTileLayerToBg(MakerMaticPreview *, int, int, int, int, int, int),
    DrawTiledWindow(BgLayer *, int, int, int, int, BgLayer *);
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
  if (IsCreationHeaderValid(scene->slotData[gMakerMaticSlot])) {
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
      SetTileLayer(&scene->preview, (u8 *)scene->thumbnails + gMakerMaticSlot * sizeof(CanvasSurface),
                            MAKERMATIC_PREVIEW_MODE, 1);
      MapTileLayerToBg(&scene->preview, THUMBNAIL_X, THUMBNAIL_Y, 0, 1, 0, 0);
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
      FillTilemapRange(&gSubBg3, 0);
      break;
    case MAKERMATIC_KIND_RECORD:
      break;
    case MAKERMATIC_KIND_COMIC:
      break;
    }
  }
}
