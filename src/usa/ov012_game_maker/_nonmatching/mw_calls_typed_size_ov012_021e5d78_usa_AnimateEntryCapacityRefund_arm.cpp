/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepMakerObjectDelete ov012_021e5d78_usa_AnimateEntryCapacityRefund
#define gMakerArtItem target_021a2ca8
#define DrawNumber target_02037970
#define SetMotionReverse target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define GetFreeObjectTileCount target_0203135c
#define CountObjectArtBlocks target_02031188
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define ShowArtCapacityDigits target_021e87d4
#define DeleteObjectArt target_02030328
#define DrawMakerObjectIcons target_021e7318
#define RefreshMakerArtButtons target_021e8460
#define LayoutMakerAnimationPreviews target_021e896c
#define gSaveWriteRecord target_021cb850
#define gWorkCreation target_021b5d24
#define gMainBg1 target_021a0ae4
#define gMakerObject target_021a2c98
#define CountArtBlocks target_02031200
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 *gSaveWriteRecord;
extern u8 gWorkCreation[], gSaveManagerHigh[], gMainBg1[],
    gBgLayers[];
extern int gMakerObject, gMakerArtItem;
u16 GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int);
int CountArtBlocks(u8 *, int, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawNumberAlt(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), ShowArtCapacityDigits(u8 *, int),
    DeleteObjectArt(u8 *, int), DrawMakerObjectIcons(u8 *), RefreshMakerArtButtons(u8 *),
    LayoutMakerAnimationPreviews(u8 *, int, int), SetMotionReverse(u8 *, int);
}

/* Step of deleting an object: counts the free capacity up by the object's
 * blocks in a window "points + blocks = sum", with a tick for every other
 * one, and half a second after the count deletes the art. Returns 1 then, 0
 * before. */
extern "C" int StepMakerObjectDelete(u8 *scene,
                                                             u8 *animation) {
  int amount;
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  amount = *(int *)(animation + 12) >> 12;
  u16 available = GetFreeObjectTileCount((*owner));
  u16 needed = CountObjectArtBlocks((*owner), gMakerArtItem - 1);
  if (needed >= amount && (amount & 1))
    PlaySoundEffect(scene + 0x285c, 39);
  if (amount > needed)
    amount = needed;
  u8 *layer = (gBgLayers + 20);
  CopyTilemap(layer, 3, 5, scene + 0x2820);
  DrawNumberAlt(layer, 9, 7, available + amount, 3, 15);
  DrawNumber(layer, 17, 7, needed - amount, 3, 15);
  DrawNumber(layer, 25, 7, available + needed, 3, 15);
  ShowArtCapacityDigits(scene, available + amount);
  if (*(int *)(animation + 12) < (needed + 30) * 4096)
    return 0;
  DeleteObjectArt((*owner), gMakerArtItem - 1);
  DrawMakerObjectIcons(scene);
  RefreshMakerArtButtons(scene);
  LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
  SetMotionReverse(scene + 0xcca4, 0);
  SetMotionReverse(scene + 0xd05c, 0);
  return 1;
}