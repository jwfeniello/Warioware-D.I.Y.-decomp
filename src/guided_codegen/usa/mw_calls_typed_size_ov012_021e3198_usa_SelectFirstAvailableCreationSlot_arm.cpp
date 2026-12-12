/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFirstAvailableCreationSlot_021e3198 ov012_021e3198_usa_SelectFirstAvailableCreationSlot
#define SetControlVisibility target_0200ea20
#define IsObjectSlotUsed target_02030964
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
#define SetControlPositionAndRefresh target_0200ef44
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef void (*Tick)(u8 *, int);
extern "C" {
extern u8 target_021a0b20[], target_021a0b48[], target_021a0ad0[];
extern int target_021ea1a8[];
extern MemberCallbackRecord target_021ecd00[];
void LoadTileResourceAt(u8 *, int, u8 *), CopyTilemap(u8 *, int, int, u8 *),
    SetControlVisibility(u8 *, int), SetControlPositionAndRefresh(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    RestartControlAnimation(u8 *, u16);
}
extern "C" {
extern int target_021a2ca8, target_021a2c98;
extern u8 *target_021cb850;
int IsObjectSlotUsed(u8 *, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), target_021e896c(u8 *, int, int),
    SetAnimationActive(u8 *, int);
}
struct Tile {
  u16 low : 12, palette : 4;
};
extern "C" u8 target_021cad24[];

extern "C" void SelectFirstAvailableCreationSlot_021e3198(u8 *scene) {
  int i = 0;
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  *(int *)(scene + 0x1e800) = target_021a2ca8;
  for (i = 0; i < 15; i++) {
    if (IsObjectSlotUsed((*owner), i)) {
      u8 *w = scene + 0x9a54 + (i + 1) * 368;
      *(u16 *)(w + 356) = (*(u16 *)(w + 356) & ~0xf000) | 8192;
      w[32] |= 128;
    }
  }
  u8 *old = scene + 0x9a54 + *(int *)(scene + 0x1e800) * 368;
  *(u16 *)(old + 356) = (*(u16 *)(old + 356) & ~0xf000) | 4096;
  for (int i = 0; i < 15; i++) {
    if (!IsObjectSlotUsed((*owner), i)) {
      target_021a2ca8 = i + 1;
      target_021a2c98 = target_021a2ca8 - 1;
      break;
    }
  }
  MoveSpriteToObjectPos(scene + 0xb2c4, scene + 0x9a54 + target_021a2ca8 * 368, 8, 4);
  target_021e896c(scene, target_021a2ca8 - 1, 0);
  SetAnimationActive(scene + 0xcca4, 0);
  SetAnimationActive(scene + 0xd05c, 0);
  scene[0x28b4] |= 128;
  SetControlVisibility(scene + 0x3d54, 0);
  SetControlVisibility(scene + 0x43ec, 1);
}
