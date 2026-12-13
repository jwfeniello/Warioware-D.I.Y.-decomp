/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobPartIcon ov015_021e15c8_usa_RenderRuleFramePreview
#define gSaveManagerHigh target_021cad24
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define CopyBackgroundArea target_021e16e8
#define CopyCanvasToVram target_01ff8724
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
void ConstructImageBuffer(CanvasSurface *), DestructImageBuffer(CanvasSurface *),
    InitCanvasSurface(CanvasSurface *, int, int), FillCanvas(CanvasSurface *, int),
    DrawScaledObjectFrame(u8 *, CanvasSurface *, int, int, int, int, int, int, int, int),
    CopyBackgroundArea(JobEditor *, u8 *, CanvasSurface *, int, int, int, int, int),
    CopyCanvasToVram(CanvasSurface *, int, int);
int GetSpriteTileNumber(u8 *);
}

/* The icon: a 32 x 32 OBJ (4 x 4 tiles) showing the part at half size,
 * centred. */
#define ICON_TILES 4
#define ICON_AREA 64
/* VRAM target of the icon (GRAPHICS_* of wwdiy/canvas.h). */
#define ICON_TARGET 24

/* Draws a part at half size into the icon sprite `image`: the object
 * frame or the background area, as it is in the game being worked on. The
 * canvas's clip origin (clipLeft, clipTop) is where the drawing starts. */
extern "C" void DrawJobPartIcon(JobEditor *editor, u8 *image,
                                       JobPart *part) {
  int x = (ICON_AREA - part->width) / 4, y = (ICON_AREA - part->height) / 4;
  CanvasSurface canvas;
  ConstructImageBuffer(&canvas);
  InitCanvasSurface(&canvas, ICON_TILES, ICON_TILES);
  FillCanvas(&canvas, 0);
  canvas.clipLeft = x;
  canvas.clipTop = y;
  if (part->object >= 0)
    DrawScaledObjectFrame((u8 *)gSaveManagerHigh.writeRecord, &canvas, part->object,
                    part->animation, part->frame, part->x, part->y, part->width, part->height, 2);
  else
    CopyBackgroundArea(editor, (u8 *)gSaveManagerHigh.writeRecord, &canvas, part->x, part->y,
                    part->width, part->height, 2);
  CopyCanvasToVram(&canvas, ICON_TARGET, GetSpriteTileNumber(image) * SCENE_OBJ_TILE_BYTES);
  DestructImageBuffer(&canvas);
}
