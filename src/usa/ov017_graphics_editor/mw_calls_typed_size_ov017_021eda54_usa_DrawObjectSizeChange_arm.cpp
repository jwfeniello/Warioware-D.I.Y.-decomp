/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSizeChange_021eda54 ov017_021eda54_usa_DrawObjectSizeChange
#define DrawNumber target_02037970
#define gSaveWriteRecord target_021cb850
#define gGraphicsEditObject target_021a2bcc
#define gMainBg1 target_021a0ae4
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define CopyTilemap target_02008fe0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the microgame being edited */
extern int gGraphicsEditObject; /* object being edited */
extern u8 gMainBg1[]; /* the BG layer the panel is drawn on */
int GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
void CopyTilemap(u8 *, int, int, GraphicsImageC *),
    DrawNumber(u8 *, int, int, int, int, int);
}

/* Draws the tile cost panel of adding (subtract set) or removing a frame:
 * the panel tilemap (tilemaps[12] or [13]) at (3, 5), then the free object
 * tiles, the tiles of one frame and the result (free - frame when
 * subtract is set, free + frame otherwise), each with 15 as the last
 * argument of DrawNumber. */
extern "C" void DrawObjectSizeChange_021eda54(GraphicsEditor *editor, int subtract) {
  u8 **const game = &gSaveWriteRecord;
  int total = GetFreeObjectTileCount((*game));
  int part = GetObjectFrameTileCount((*game), gGraphicsEditObject);
  int result = subtract ? total - part : total + part;
  u8 *const layer = gMainBg1;
  CopyTilemap(layer, 3, 5, subtract ? &editor->tilemaps[12] : &editor->tilemaps[13]);
  DrawNumber(layer, 9, 7, total, 3, 15);
  DrawNumber(layer, 17, 7, part, 3, 15);
  DrawNumber(layer, 25, 7, result, 4, 15);
}
