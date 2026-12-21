
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern struct GraphicsContext {
  u8 *data;
} gSaveWriteRecord; /* the microgame being edited */
extern int gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame; /* object, animation, frame being edited */
int GetObjectArtFrameCount(u8 *, int, int), GetObjectSize(u8 *, int),
    GetSpriteTileNumber(unsigned char *);
u8 *AllocWithFlags(int, int), *GetObjectFrameTiles_02031498(u8 *, int, int, int);
void ConstructImageBuffer(GraphicsSurface *), InitObjectFrameCanvas(GraphicsSurface *, int),
    DestructImageBuffer(GraphicsSurface *), ReadPackedTileRegion(GraphicsCanvas *, u8 *),
    WritePackedTileRegion(GraphicsSurface *, u8 *), FreeHeapLocked(u8 *),
    CopyToVram(int, u8 *, int, unsigned);
void StartMotionDelay(void *, int);
/* The callback table at 02202600 as word pairs. A local union: copying a
 * GraphicsCallback makes the C++ compiler emit an assignment operator. */
union Point {
  struct {
    int x, y;
  };
  int xy[2];
};
extern Point gPaintScreenCallbacks[];
}

/* End callback of the slide to the frame stage of the frame picker (entry
 * 36): restarts animation 7 of the scene's control with
 * ShowFramePickerPrompt (entry 35) as its end callback, then draws every
 * frame of the picked animation into the sprite tiles of
 * framePreviewSprites[frame] on the main engine. The frame being edited is
 * taken from its canvas, the others from the microgame data. */
extern "C" void RenderGraphicsSelectionFrames(GraphicsEditor *editor) {
  u8 *ctx = (u8 *)&gSaveWriteRecord;
  StartMotionDelay(&editor->vtable38, 7);
  Point p = {gPaintScreenCallbacks[35].x, gPaintScreenCallbacks[35].y - 112};
  *(Point *)&editor->animationEndCallback = p;
  int count =
      GetObjectArtFrameCount(*(u8 **)ctx, gGraphicsEditObject, editor->pickerAnimation);
  int size = GetObjectSize(*(u8 **)ctx, gGraphicsEditObject);
  GraphicsSurface preview;
  ConstructImageBuffer(&preview);
  InitObjectFrameCanvas(&preview, size);
  for (int i = 0; i < count; ++i) {
    /* framePreviewSprites[i].image from the array's byte address (0x18A18):
     * the member form folds the offsets and compiles differently. */
    unsigned short tile =
        GetSpriteTileNumber(((GraphicsWidget *)((u8 *)editor + 0x18a18))[i].image);
    if (gGraphicsEditAnimation == editor->pickerAnimation && gGraphicsEditFrame == i) {
      u8 *data =
          AllocWithFlags(editor->canvas[gGraphicsEditFrame][editor->canvasBuffer].surface.size,
                          0);
      ReadPackedTileRegion(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                      data);
      WritePackedTileRegion(&preview, data);
      FreeHeapLocked(data);
    } else
      WritePackedTileRegion(&preview, GetObjectFrameTiles_02031498(*(u8 **)ctx, gGraphicsEditObject,
                                                editor->pickerAnimation, i));
    CopyToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, preview.pixels, tile * 128, preview.size);
  }
  DestructImageBuffer(&preview);
}
