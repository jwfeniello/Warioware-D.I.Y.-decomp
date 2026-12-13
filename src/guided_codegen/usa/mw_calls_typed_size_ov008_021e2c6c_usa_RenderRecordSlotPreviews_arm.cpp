/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerGameThumbnails ov008_021e2c6c_usa_RenderRecordSlotPreviews
#define gRandom target_01ffe200
#define IsValidArchiveHeader target_0202da58
#define NextMicrogameRandomValue target_01ff8024
#define Alloc target_02002840
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define InitCanvasSurface target_01ff82f0
#define DrawMicrogameThumbnail target_0202c934
#define DestructMicrogameRuntime target_01ff9ca0
#define OperatorDelete_02002878 target_02002878
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gRandom[];
int IsValidArchiveHeader(u8 *), NextMicrogameRandomValue(u8 *);
u8 *Alloc(unsigned), *ConstructMicrogameRuntime_01ff9bc0(u8 *);
void ResetMicrogameRuntime(u8 *, int), DecodeMicrogameRulesAndInitializeObjects(u8 *),
    InitCanvasSurface(CanvasSurface *, int, int),
    DrawMicrogameThumbnail(u8 *, CanvasSurface *, int, int, int), DestructMicrogameRuntime(u8 *),
    OperatorDelete_02002878(u8 *), InitPreviewDescriptor(MakerMaticPreview *, CanvasSurface *, int, int),
    GetSpriteTileOffsetForEngine(MakerMaticPreview *);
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
    if (IsValidArchiveHeader(game)) {
      runtime = Alloc(MICROGAME_RUNTIME_SIZE);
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
  InitPreviewDescriptor(&scene->preview, &scene->thumbnails[gMakerMaticSlot], MAKERMATIC_PREVIEW_MODE,
                  1);
  GetSpriteTileOffsetForEngine(&scene->preview);
}
