#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
int IsCreationHeaderValid(u8 *), NextMicrogameRandomValue(u8 *);
u8 *OperatorNew(unsigned), *ConstructMicrogameRuntime_01ff9bc0(u8 *);
void ResetMicrogameRuntime(u8 *, int), DecodeMicrogameRulesAndInitializeObjects(u8 *),
    InitCanvasSurface(CanvasSurface *, int, int),
    DrawMicrogameThumbnail(u8 *, CanvasSurface *, int, int, int), DestructMicrogameRuntime(u8 *),
    OperatorDelete_02002878(u8 *), SetTileLayer(MakerMaticPreview *, CanvasSurface *, int, int),
    QueueTileLayerUpload(MakerMaticPreview *);
}
/* The microgame runtime object (wwdiy/microgame.h); its first word is the
 * game it runs. */
#define MICROGAME_RUNTIME_SIZE 0x321e4
#define THUMBNAIL_WIDTH 24             /* in tiles */
#define THUMBNAIL_HEIGHT 16

/* Draws the game thumbnails of the slot screen (games only): for each
 * filled slot a microgame runtime is built on the slot's game, its rules
 * decoded and its first picture drawn into the slot's thumbnail
 * (24 x 16 tiles); then the chosen slot's thumbnail is put in the
 * preview. */
extern "C" void DrawMakerGameThumbnails(MakerMatic *scene) {
  u8 *runtime;
  u8 *game;
  int i;
  if (gMakerMaticKind)
    return;
  for (i = 0; i < MAKERMATIC_SLOTS; i++) {
    game = scene->slotData[i];
    if (IsCreationHeaderValid(game)) {
      runtime = OperatorNew(MICROGAME_RUNTIME_SIZE);
      if (runtime)
        runtime = ConstructMicrogameRuntime_01ff9bc0(runtime);
      ResetMicrogameRuntime(runtime, NextMicrogameRandomValue(gRandom));
      *(u8 **)runtime = game;
      DecodeMicrogameRulesAndInitializeObjects(runtime);
      CanvasSurface *thumbnail = &scene->thumbnails[i];
      InitCanvasSurface(thumbnail, THUMBNAIL_WIDTH, THUMBNAIL_HEIGHT);
      DrawMicrogameThumbnail(runtime, thumbnail, 1, 0, 1);
      if (runtime) {
        DestructMicrogameRuntime(runtime);
        OperatorDelete_02002878(runtime);
      }
    }
  }
  SetTileLayer(&scene->preview, &scene->thumbnails[gMakerMaticSlot], MAKERMATIC_PREVIEW_MODE,
                  1);
  QueueTileLayerUpload(&scene->preview);
}
