#include "wwdiy/save_access.h"

extern "C" {
extern u8 gBgLayers[];
extern int gMakerArtItem;
u16 GetFreeObjectTileCount(u8 *), CountObjectArtBlocks(u8 *, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawTwoRowNumber(u8 *, int, int, int, int, int),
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
  int amount = *(int *)(animation + 12) >> 12;
  u16 available = GetFreeObjectTileCount(gSaveManager.EditedGame());
  int needed = CountObjectArtBlocks(gSaveManager.EditedGame(), gMakerArtItem - 1);
  if (needed >= amount && (amount & 1))
    PlaySoundEffect(scene + 0x285c, 39);
  if (amount > needed)
    amount = needed;
  u8 *layer = (gBgLayers + 20);
  CopyTilemap(layer, 3, 5, scene + 0x2820);
  DrawTwoRowNumber(layer, 9, 7, available + amount, 3, 15);
  DrawNumber(layer, 17, 7, needed - amount, 3, 15);
  DrawNumber(layer, 25, 7, available + needed, 3, 15);
  ShowArtCapacityDigits(scene, available + amount);
  if (*(int *)(animation + 12) < (needed + 30) * 4096)
    return 0;
  DeleteObjectArt(gSaveManager.EditedGame(), gMakerArtItem - 1);
  DrawMakerObjectIcons(scene);
  RefreshMakerArtButtons(scene);
  LayoutMakerAnimationPreviews(scene, gMakerArtItem - 1, 0);
  SetMotionReverse(scene + 0xcca4, 0);
  SetMotionReverse(scene + 0xd05c, 0);
  return 1;
}
