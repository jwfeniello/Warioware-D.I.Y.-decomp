/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateObjectEditorCapacity ov017_021fcde8_usa_AnimateObjectEditorCapacity
#define DrawNumber target_02037970
#define GetFreeObjectTileCount target_0203135c
#define CountObjectAnimations target_02031408
#define GetObjectAnimationCapacity target_02031200
#define GetObjectAnimationByte16 target_02031458
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define PlaySoundEffect target_02005ba4
#define GetObjectFrameTileCount target_0203127c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c64, target_021a2ba0, target_021a2ba4;
extern u8 *target_021cb850;
extern u8 target_021a0ae4[];
int GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *),
    CountObjectAnimations(u8 *, int), GetObjectAnimationCapacity(u8 *, int, int),
    GetObjectAnimationByte16(u8 *, int, int);
void CopyTilemap(u8 *, int, int, u8 *),
    DrawNumber(u8 *, int, int, int, int, int),
    DrawNumberAlt(u8 *, int, int, int, int, int), PlaySoundEffect(u8 *, int);
}

extern "C" int AnimateObjectEditorCapacity(u8 *s,
                                                              u8 *clock) {
  int frame;
  int available;
  u8 **const game = &target_021cb850;
  int cost;
  frame = *(int *)(clock + 12) >> 12;
  available = GetFreeObjectTileCount(*game);
  if (CountObjectAnimations(*game, target_021a2c64) == 1)
    available += GetObjectAnimationCapacity(*game, target_021a2c64, target_021a2ba0);
  cost = GetObjectAnimationByte16(*game, target_021a2ba4, *(int *)(s + 0xfbd0)) *
         (*(int *)(s + 0xfbcc));
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  u8 *const layer = target_021a0ae4;
  CopyTilemap(layer, 3, 5, s + 0x262c);
  DrawNumberAlt(layer, 9, 7, available - frame, 3, 15);
  DrawNumber(layer, 17, 7, cost - frame, 3, 15);
  DrawNumber(layer, 25, 7, available - cost, 3, 15);
  return *(int *)(clock + 12) >= (cost + 30) * 4096;
}
