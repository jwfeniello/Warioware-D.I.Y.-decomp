/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateCreationModePanels ov012_021e2da4_usa_AnimateCreationModePanels
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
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
struct Panel {
  virtual void method0();
  virtual void method1();
  virtual void method2();
  virtual void update(int);
};

extern "C" void AnimateCreationModePanels(u8 *scene) {
  LoadTileResourceAt(target_021a0b20, 0, scene + 0x2744);
  CopyTilemap(target_021a0b48, 4, 4, scene + 0x2758);
  SetControlVisibility(scene + 0x18c64, *(int *)(scene + 0x1e824) == 0);
  SetControlVisibility(scene + 0x1a88c, *(int *)(scene + 0x1e824) == 1);
  *(int *)(scene + 101700) = 0;
  SetControlPositionAndRefresh(scene + 101692, 80, 104);
  SetSpriteAnimationIndex(scene + 101892, 199);
  ((Panel *)(scene + 101692))->update(16384);
  *(int *)(scene + 108908) = 0;
  SetControlPositionAndRefresh(scene + 108900, 80, 104);
  SetSpriteAnimationIndex(scene + 109100, 199);
  ((Panel *)(scene + 108900))->update(16384);
  SetControlPositionAndRefresh(scene + 0x18c64, 0, 0);
  MoveWidgetToAbsolutePositionAlt(scene + 0x18c64, -480, 0, 240, 1);
  SetControlPositionAndRefresh(scene + 0x1a88c, 0, 0);
  MoveWidgetToAbsolutePositionAlt(scene + 0x1a88c, -960, 0, 480, 1);
  u8 *owner = scene;
  if (scene)
    owner = scene + 56;
  *(u8 **)(scene + 0x18344) = owner;
  RestartControlAnimation(scene + 0x182ec,
                  target_021ea1a8[*(int *)(scene + 0x1e824)] - 15);
  MemberCallbackRecord cb = target_021ecd00[68];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0x183a0) = cb;
}
