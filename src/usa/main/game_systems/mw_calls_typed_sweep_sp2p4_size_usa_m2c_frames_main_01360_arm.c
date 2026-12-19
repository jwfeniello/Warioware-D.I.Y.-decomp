/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCanvasIntoObjectFrame main_0202cf38_usa_m2c_sweep_sp2p4_frame_38_s
#define EraseObjectFrameRect main_0202cfec_usa_m2c_sweep_sp2p4_frame_30_s
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define ReadPackedTileRegion target_01ff8ab0
#define WritePackedTileRegion target_01ff8bc4
#define GetObjectSize target_02030fec
#define GetObjectFrameTiles_02031498 target_02031498
#define FillCanvasRect target_01ff842c
#define CopySurfacePixelRegion target_01ff84c8
/* NAMES END */
#include "wwdiy/canvas.h"

void ConstructImageBuffer();
void DestructImageBuffer();
void InitCanvasSurface();
void FillCanvasRect();
void CopySurfacePixelRegion();
void ReadPackedTileRegion();               /* surface -> packed tiles */
void WritePackedTileRegion();              /* packed tiles -> surface */
int GetObjectSize();
int GetObjectFrameTiles_02031498();        /* the frame's pixels in the game, 0 when there are none */

/* Both functions change a frame of an object's art in the game data: they
 * unpack its tiles into a canvas of the frame's size ((size + 1) * 2 tiles
 * square), draw there and pack it again. They do nothing when the frame does
 * not exist. */

/* Copies the whole canvas `source` into the frame with its top left corner
 * at (x, y). */
void DrawCanvasIntoObjectFrame(int game, CanvasSurface *source, int object, int art, int frame, int x, int y) {
    CanvasSurface canvas;
    int packed;
    int tiles;

    tiles = (GetObjectSize(game, object) + 1) * 2;
    packed = GetObjectFrameTiles_02031498(game, object, art, frame);
    if (packed != 0) {
        ConstructImageBuffer(&canvas);
        InitCanvasSurface(&canvas, tiles, tiles);
        WritePackedTileRegion(&canvas, packed);
        CopySurfacePixelRegion(&canvas, x, y, source->widthTiles * CANVAS_TILE, source->heightTiles * CANVAS_TILE,
                               source, 0, 0);
        ReadPackedTileRegion(&canvas, packed);
        DestructImageBuffer(&canvas);
    }
}

/* Clears a width x height rectangle of the frame at (x, y). */
void EraseObjectFrameRect(int game, int object, int art, int frame, int x, int y, int width, int height) {
    CanvasSurface canvas;
    int packed;
    int tiles;

    tiles = (GetObjectSize() + 1) * 2;     /* (game, object), still in their registers */
    packed = GetObjectFrameTiles_02031498(game, object, art, frame);
    if (packed != 0) {
        ConstructImageBuffer(&canvas);
        InitCanvasSurface(&canvas, tiles, tiles);
        WritePackedTileRegion(&canvas, packed);
        FillCanvasRect(&canvas, x, y, width, height, 0);
        ReadPackedTileRegion(&canvas, packed);
        DestructImageBuffer(&canvas);
    }
}
