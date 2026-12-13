/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationPreviews ov017_021fe09c_usa_RefreshObjectAnimationPreviews
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define GetObjectSize target_02030fec
#define InitFramePreviewCanvas target_02035d60
#define DrawObjectFrameTilePreview target_021fe128
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern void *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsSelectorObject;   /* object shown in the animation selector */
/* The frame count of animation (object, animation) and the size of an object. */
int GetObjectArtFrameCount(void *, int, int), GetObjectSize(void *, int);
void InitFramePreviewCanvas(GraphicsSurface *, int),
    DrawObjectFrameTilePreview(GraphicsWidget *, GraphicsSurface *, int, int, int);
}

/* For each animation of the selector object that has frames, draws its
 * frame 0 into animationPreviews[animation] and the sprite tiles of
 * animationPreviewSprites[animation]. */
extern "C" void RefreshObjectAnimationPreviews(GraphicsObjectMenu *menu) {
  int i;
  void **g = &gSaveWriteRecord;
  for (i = 0; i < 4; ++i) {
    if (GetObjectArtFrameCount(*g, gGraphicsSelectorObject, i)) {
      int size = GetObjectSize(*g, gGraphicsSelectorObject);
      InitFramePreviewCanvas(&menu->animationPreviews[i], size);
      DrawObjectFrameTilePreview(&menu->animationPreviewSprites[i], &menu->animationPreviews[i],
                                 gGraphicsSelectorObject, i, 0);
    }
  }
}
