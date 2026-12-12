/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMenuScreenBackgrounds ov002_021e69a8_usa_LoadMenuScreenBackgrounds
#define LoadScreenTilemap target_02009380
#define LoadBackgroundDefault target_02007f08
#define CopyTilesWithDefault target_01ff87cc
#define LoadCharacterGraphicsFile target_020088e0
#define FillTilemapRange target_02008e20
#define InitAndSetField40 target_020176ac
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define FillTilemapSequence target_02009770
#define GetBackgroundLayerIndex target_02009c9c
#define SceneThunk_InitScene_021ed30c target_021ed30c
#define Thunk_DeletingDestructMicrogameScene_021ed32c target_021ed32c
#define LoadTwoResources target_0200136c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define DmaCopyGraphicsTiles_020084d0 target_020084d0
#define DrawTextToBackgroundLayer target_02016fe4
#define LoadMenuBackgroundResources target_02040bd0
#define LoadMenuScreenResource target_02040c04
/* NAMES END */
struct Flags {
  unsigned char low : 3, alternate : 1, high : 4;
};
extern "C" {
extern int target_021a2bdc;
extern unsigned target_021ed24c[];
extern char target_021a0a38[], target_021a0a6c[], target_021a0ad0[],
    SceneThunk_InitScene_021ed30c[], Thunk_DeletingDestructMicrogameScene_021ed32c[], target_021ed35c[],
    target_021f2414[], target_021f2420[], target_021f257c[], target_021f2590[],
    target_021f25a0[], target_021f25b0[], target_021f25c0[], target_021f25d4[],
    target_021f25e8[], target_021f25f8[], target_021f260c[], target_021f261c[],
    target_021f262c[], target_021f263c[], target_021f264c[], target_021f2660[],
    target_021f2678[];
void CopyTilesWithDefault(unsigned, unsigned, unsigned);
void QueueCanvasToVramDmaCopy(unsigned, unsigned, unsigned, unsigned, unsigned);
void LoadTwoResources(unsigned);
void LoadBackgroundDefault(unsigned, unsigned, unsigned, unsigned);
void LoadBackgroundGraphicsFromHeader(unsigned);
void DmaCopyGraphicsTiles_020084d0(unsigned, unsigned, unsigned);
void LoadCharacterGraphicsFile(unsigned, unsigned, unsigned, unsigned);
void FillTilemapRange(unsigned, unsigned);
void LoadTileResourceAt(unsigned, unsigned, unsigned);
void LoadScreenTilemap(unsigned, const void *, unsigned, unsigned);
void FillTilemapSequence(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
unsigned GetBackgroundLayerIndex(unsigned);
void DrawTextToBackgroundLayer(unsigned, unsigned, unsigned, unsigned, unsigned,
                     unsigned);
void InitAndSetField40(unsigned, unsigned);
void LoadMenuBackgroundResources(unsigned);
void LoadMenuScreenResource(unsigned);
}

extern "C" void LoadMenuScreenBackgrounds(unsigned scene,
                                                             unsigned page,
                                                             int upper,
                                                             int lower) {
  unsigned title;

  LoadTwoResources(((unsigned)target_021f2414));
  unsigned palettes = (unsigned)target_021a0a6c;
  unsigned layers = (unsigned)target_021a0ad0;
  if (upper != 0) {
    switch (page) {

    case 0:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)target_021f2420), 0);
      CopyTilesWithDefault(scene + 0x2638, 0x24, 0);
      LoadScreenTilemap(layers + 0x50, target_021f2590, 0, 0);
      LoadScreenTilemap(layers + 0x64, target_021f25a0, 0, 0);
      FillTilemapRange(layers + 0x8C, 0U);
      FillTilemapSequence(layers + 0x8C, 5U, 4, 0xD001U, 0x17U, 0x11U);
      break;
    case 1:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)target_021f2420), 0);
      CopyTilesWithDefault(scene + 0x2638, 0x24, 0);
      LoadScreenTilemap(layers + 0x50, target_021f2590, 0, 0);
      break;
    case 2:
    case 3:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      CopyTilesWithDefault(((target_021a2bdc * 0x28) + (scene + 0x24F8)), 0x24, 0);
      CopyTilesWithDefault(scene + 0x2660, 0x25, 0);
      LoadScreenTilemap(
          layers + 0x50, (const void *)(*(unsigned *)(((unsigned)target_021ed35c) + (target_021a2bdc * 4))), 0,
          0);
      FillTilemapRange(layers + 0x64, 0U);
      break;
    case 4:
    case 5:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      CopyTilesWithDefault(((target_021a2bdc * 0x28) + (scene + 0x24F8)), 0x24, 0);
      LoadScreenTilemap(
          layers + 0x50, (const void *)(*(unsigned *)(((unsigned)target_021ed35c) + (target_021a2bdc * 4))), 0,
          0);
      LoadMenuBackgroundResources(scene + 0x12854);
      LoadMenuScreenResource(scene + 0x12854);
      break;
    case 6:
      LoadScreenTilemap(layers + 0x50, (const void *)(target_021ed24c[0x11C / 4]), 0,
                      0);
      break;
    case 7:
      LoadBackgroundDefault(palettes, 0x24, ((unsigned)target_021f25b0), 0);
      CopyTilesWithDefault(scene + 0x24F8, 0x24, 0);
      LoadCharacterGraphicsFile(0x25, ((unsigned)target_021f25c0), 0, 1);
      LoadScreenTilemap(layers + 0x50, (const void *)(target_021ed24c[0x110 / 4]), 0,
                      0);
      break;
    }
  }
  if (lower != 0) {
    switch (page) {

    case 0:
    case 1:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f2420), 0);
      CopyTilesWithDefault(scene + 0x2638, 0x14, 0);
      LoadScreenTilemap(layers, target_021f25d4, 0, 0);
      FillTilemapRange(layers + 0x28, 0U);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 2:
    case 3:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f2420), 0);
      CopyTilesWithDefault(scene + 0x2638, 0x14, 0);
      QueueCanvasToVramDmaCopy(((target_021a2bdc * 0x28) + (scene + 0x2598)), 0x17, 0, 0,
                      0x4000);
      QueueCanvasToVramDmaCopy(((target_021a2bdc * 0x28) + (scene + 0x2598)), 0x16, 0, 0,
                      0x4000);
      LoadScreenTilemap(layers, target_021f25d4, 0, 0);
      LoadTileResourceAt(layers + 0x3C, 0,
                      ((target_021a2bdc * 0x14) + (scene + 0x26B0)));
      LoadTileResourceAt(layers + 0x28, 0, layers + 0x3C);
      *(unsigned char *)((((GetBackgroundLayerIndex(0x17) * 0x14) + layers)) + 0x10) =
          1;
      *(unsigned char *)((((GetBackgroundLayerIndex(0x16) * 0x14) + layers)) + 0x10) =
          1;
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 4:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f25e8), 0);
      LoadCharacterGraphicsFile(
          0x14,
          *(unsigned *)(((unsigned)SceneThunk_InitScene_021ed30c) + (target_021a2bdc * 4)), 0,
          1);
      LoadCharacterGraphicsFile(0x17, ((unsigned)target_021f25f8), 0, 1);
      LoadScreenTilemap(layers + 0x3C, target_021f260c, 0, 0);
      LoadScreenTilemap(
          layers, (const void *)(*(unsigned *)(((unsigned)Thunk_DeletingDestructMicrogameScene_021ed32c) + (target_021a2bdc * 4))), 0,
          0);
      return;
    case 5:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f261c), 0);
      DmaCopyGraphicsTiles_020084d0(0x17, 0, 0x8000);
      LoadCharacterGraphicsFile(0x14, target_021ed24c[0xCC / 4],
                      0, 1);
      LoadScreenTilemap(
          layers, (const void *)(target_021ed24c[0xEC / 4]), 0, 0);
      LoadScreenTilemap(layers + 0x28, target_021f262c, 0, 0);
      LoadScreenTilemap(layers + 0x3C, target_021f262c, 0, 0);
      FillTilemapRange(layers + 0x3C, 0U);
      FillTilemapSequence(layers + 0x3C, 8U, 4, 0xD001U, 0x17U, 0x11U);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 6:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f261c), 0);
      LoadCharacterGraphicsFile(0x14, target_021ed24c[0xCC / 4],
                      0, 1);
      LoadScreenTilemap(
          layers, (const void *)(target_021ed24c[0xEC / 4]), 0, 0);
      LoadScreenTilemap(layers + 0x28, target_021f260c, 0, 0);
      InitAndSetField40(scene + 0x22E4, 0);
      return;
    case 7:
      LoadBackgroundDefault(palettes, 0x14, ((unsigned)target_021f263c), 0);
      LoadCharacterGraphicsFile(0x14, ((unsigned)target_021f264c), 0, 1);
      LoadBackgroundGraphicsFromHeader(0x17);
      LoadScreenTilemap(layers, target_021f2660, 0, 0);
      if (((Flags *)(scene + 0x2dc53))->alternate != 0) {
        title = ((unsigned)target_021f257c);
      } else {
        title = ((unsigned)target_021f2678);
      }
      LoadScreenTilemap(layers + 0x28, (const void *)(title), 0, 0);
      FillTilemapRange(layers + 0x3C, 0U);
      DrawTextToBackgroundLayer(scene + 0x22E4, 0x17, 1, ((unsigned)target_021a0a38), 2,
                      0x15);
      break;
    }
  }
}