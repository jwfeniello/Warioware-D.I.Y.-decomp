/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSelectedSlotCapacity ov012_021e5ff8_usa_AnimateSelectedSlotCapacity
#define DrawNumber target_02037970
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define gMainBg1 target_021a0ae4
#define CountObjectArtBlocks target_02031188
#define SetCreationCapacitySprite target_021e87d4
#define DeleteObjectArt target_02030328
#define RefreshObjectSlotButtons target_021e8460
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021b5d24[], gSaveManagerHigh[], gMainBg1[],
    gBgLayers[];
extern int target_021a2c98, target_021a2ca8;
u16 GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int);
int CountArtBlocks(u8 *, int, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawNumberAlt(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), SetCreationCapacitySprite(u8 *, int),
    DeleteObjectArt(u8 *, int), target_021e7318(u8 *), RefreshObjectSlotButtons(u8 *),
    target_021e896c(u8 *, int, int), SetAnimationActive(u8 *, int);
}

extern "C" int AnimateSelectedSlotCapacity(u8 *scene,
                                                              u8 *animation) {
  int amount = *(int *)(animation + 12) >> 12;
  u16 available = GetFreeObjectTileCount(target_021b5d24);
  int needed = 0;
  for (int i = 0; i < 4; i++)
    if ((scene + i)[0x1e828])
      needed += CountArtBlocks(*(u8 **)(gSaveManagerHigh + 0xb2c),
                                target_021a2c98, i);
  if (amount <= needed && (amount & 1))
    PlaySoundEffect(scene + 0x285c, 39);
  if (amount > needed)
    amount = needed;
  u8 *layer = (gBgLayers + 20);
  CopyTilemap(layer, 3, 5, scene + 0x280c);
  DrawNumberAlt(layer, 9, 7, available - amount, 3, 15);
  DrawNumber(layer, 17, 7, needed - amount, 3, 15);
  DrawNumber(layer, 25, 7, available - needed, 3, 15);
  return *(int *)(animation + 12) >= (needed + 30) * 4096;
}
