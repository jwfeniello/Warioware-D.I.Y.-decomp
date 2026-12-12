/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSizeChange_021e5b30 ov012_021e5b30_usa_DrawObjectSizeChange
#define DrawNumber target_02037970
#define gMainBg1 target_021a0ae4
#define GetFreeObjectTileCount target_0203135c
#define CountObjectArtBlocks target_02031188
#define CopyTilemap target_02008fe0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
extern int target_021a2ca8;
extern u8 gMainBg1[];
int GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int);
void CopyTilemap(u8 *, int, int, u8 *),
    DrawNumber(u8 *, int, int, int, int, int);
}

extern "C" void DrawObjectSizeChange_021e5b30(u8 *s, int subtract) {
  u8 **const game = &target_021cb850;
  int total = GetFreeObjectTileCount((*game));
  int part = CountObjectArtBlocks((*game), target_021a2ca8 - 1);
  if (!part)
    part = 1;
  int result = subtract ? total - part : total + part;
  u8 *const layer = gMainBg1;
  CopyTilemap(layer, 3, 5, subtract ? s + 0x280c : s + 0x2820);
  DrawNumber(layer, 9, 7, total, 3, 15);
  DrawNumber(layer, 17, 7, part, 3, 15);
  DrawNumber(layer, 25, 7, result, 4, 15);
}
