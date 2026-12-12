/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateObjectCapacityRefund ov017_021fca90_usa_AnimateObjectCapacityRefund
#define GetFreeObjectTileCount target_0203135c
#define DrawNumber target_02037970
#define SetAnimationCallback target_0200ee5c
#define GetObjectAnimationCapacity target_02031200
#define GetObjectAnimationByte target_02030fec
#define PlaySoundEffect target_02005ba4
#define CopyTilemap target_02008fe0
#define DrawNumberAlt target_02037ad4
#define ClearObjectAnimationEntry target_0203039c
#define PopulateObjectAnimationSelector target_021fd148
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define SetObjectCapacitySprite_021ff348 target_021ff348
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern u8 target_021a0ae4[];
extern int target_021a2c64, target_021a2ba4;
extern MemberCallbackRecord target_02205524[];
int GetFreeObjectTileCount(u8 *), GetObjectAnimationCapacity(u8 *, int, int),
    GetObjectAnimationByte(u8 *, int);
void PlaySoundEffect(u8 *, int), CopyTilemap(u8 *, int, int, u8 *),
    DrawNumberAlt(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int),
    ClearObjectAnimationEntry(u8 *, int, int), PopulateObjectAnimationSelector(u8 *, int, int),
    RenderResizedAnimationFrames(u8 *, int, int, int), ShowObjectAnimationFrames(u8 *, int),
    SetObjectCapacitySprite_021ff348(u8 *, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord);
}

extern "C" int AnimateObjectCapacityRefund(u8 *s,
                                                              u8 *clock) {
  int frame;
  int available;
  int cost;
  u8 *data;
  u8 **const game = &target_021cb850;
  data = *game;
  frame = *(int *)(clock + 12) >> 12;
  available = GetFreeObjectTileCount(data);
  cost = GetObjectAnimationCapacity(data, target_021a2ba4, *(int *)(s + 0xfbd0));
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(s + 0x2668, 39);
  if (frame > cost)
    frame = cost;
  u8 *const layer = target_021a0ae4;
  CopyTilemap(layer, 3, 5, s + 0x2640);
  DrawNumberAlt(layer, 9, 7, available + frame, 3, 15);
  DrawNumber(layer, 17, 7, cost - frame, 3, 15);
  DrawNumber(layer, 25, 7, available + cost, 3, 15);
  if (*(int *)(clock + 12) < (cost + 30) * 4096)
    return 0;
  ClearObjectAnimationEntry(*game, target_021a2c64, *(int *)(s + 0xfbd0));
  PopulateObjectAnimationSelector(s, target_021a2ba4, *(int *)(s + 0xfbd0));
  int style = GetObjectAnimationByte(*game, target_021a2c64);
  *(int *)(s + 0xfbd4) = target_021a2c64;
  RenderResizedAnimationFrames(s, style, 0, 0);
  ShowObjectAnimationFrames(s, style);
  SetObjectCapacitySprite_021ff348(s, GetFreeObjectTileCount(*game));
  MemberCallbackRecord cb0 = target_02205524[26];
  cb0.encodedThisAdjustment -= 112;
  SetAnimationCallback(s + 40648, 0, cb0);
  MemberCallbackRecord cb1 = target_02205524[25];
  cb1.encodedThisAdjustment -= 112;
  SetAnimationCallback(s + 41600, 0, cb1);
  return 1;
}
