/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildGamePreviewTiles main_02031678_usa_BuildGamePreviewTiles
#define Alloc target_02002840
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define MemCopy32 target_020955c4
#define ConstructMicrogameRuntime target_01ff9ca0
#define OperatorDelete_02002878 target_02002878
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned char u8;
struct Tiles {
  u8 *owner;
  u8 *data;
  u8 rest[32];
};
extern "C" {
u8 *Alloc(unsigned), *ConstructMicrogameRuntime_01ff9bc0(u8 *);
void ResetMicrogameRuntime(u8 *, int), DecodeMicrogameRulesAndInitializeObjects(u8 *),
    ConstructImageBuffer(Tiles *), InitCanvasSurface(Tiles *, int, int),
    target_0202c934(u8 *, Tiles *, int, int, int),
    MemCopy32(const void *, void *, unsigned), ConstructMicrogameRuntime(u8 *),
    OperatorDelete_02002878(u8 *), DestructImageBuffer(Tiles *);
}

extern "C" void BuildGamePreviewTiles(u8 *game) {
  u8 *preview = Alloc(0x321e4);
  if (preview)
    preview = ConstructMicrogameRuntime_01ff9bc0(preview);
  ResetMicrogameRuntime(preview, *(int *)(game + 0x18));
  *(u8 **)preview = game;
  DecodeMicrogameRulesAndInitializeObjects(preview);
  Tiles tiles;
  ConstructImageBuffer(&tiles);
  InitCanvasSurface(&tiles, 12, 8);
  target_0202c934(preview, &tiles, 1, 0, 2);
  MemCopy32(tiles.data, game + 0xea80, 0xc00);
  if (preview) {
    ConstructMicrogameRuntime(preview);
    OperatorDelete_02002878(preview);
  }
  DestructImageBuffer(&tiles);
}
