/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobPartWithLayers ov015_021e1860_usa_RenderRulePreviewLayers
#define gSaveManagerHigh target_021cad24
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawScaledObjectFrame target_0202ce24
#define GetJobPart target_021e1a2c
#define CopyObjectFrameTilesToCanvas target_0202cf38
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
extern "C" {
JobPart *GetJobPart(JobEditor *, int);
void CopyObjectFrameTilesToCanvas(u8 *game, CanvasSurface *, int object, int animation, int frame, int x, int y);
}

/* Draws part `index` at full size into a canvas of its size and then each
 * of its layers over it (JobPart.layers, object -1 none). The canvas is
 * destroyed at the end without being used; probably the drawing calls
 * have a side effect on the game, or this is left over. */
extern "C" void DrawJobPartWithLayers(JobEditor *editor, int index) {
  JobPart *part = GetJobPart(editor, index);
  if (part) {
    int i;
    int width = part->width, height = part->height;
    CanvasSurface canvas;
    ConstructImageBuffer(&canvas);
    InitCanvasSurface(&canvas, width / 8, height / 8);
    FillCanvas(&canvas, 0);
    u8 **game = (u8 **)&gSaveManagerHigh.writeRecord;
    DrawScaledObjectFrame(*game, &canvas, part->object, part->animation, part->frame, part->x, part->y,
                    part->width, part->height, 1);
    for (i = 0; i < 9; i++) {
      /* layers[i], addressed as part + i * 16 and then the member: the
       * plain index compiles to other address arithmetic. */
      JobPartLayer *layer = ((JobPart *)((u8 *)part + i * sizeof(JobPartLayer)))->layers;
      if (layer->object >= 0)
        CopyObjectFrameTilesToCanvas(*game, &canvas, layer->object, layer->animation,
                        layer->frame, layer->x, layer->y);
    }
    DestructImageBuffer(&canvas);
  }
}
