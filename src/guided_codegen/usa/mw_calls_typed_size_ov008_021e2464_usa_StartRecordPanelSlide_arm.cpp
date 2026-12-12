/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartRecordPanelSlide ov008_021e2464_usa_StartRecordPanelSlide
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Widget {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void set(int);
};
extern "C" {
extern u8 target_021e63a4[], target_021a0b20[], target_021e6524[];
extern int target_021e37bc[];
extern MemberCallbackRecord target_021e5540[];
void LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    SetControlPositionAndRefresh(u8 *, int, int), SetSpriteAnimationIndex(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    RestartControlAnimation(u8 *, unsigned short);
}
struct First {
  u8 head[56];
};
struct Parent {
  u8 value;
};
struct Scene : First, Parent {};

extern "C" void StartRecordPanelSlide(u8 *s) {
  LoadTwoResources(target_021e63a4);
  LoadScreenTilemap(target_021a0b20, target_021e6524, 0, 0);
  SetControlPositionAndRefresh(s + 0x257cc, 80, 104);
  SetSpriteAnimationIndex(s + 0x25894, 120);
  ((Widget *)(s + 0x257cc))->set(0x4000);
  SetControlPositionAndRefresh(s + 0x273f4, 0, 0);
  MoveWidgetToAbsolutePositionAlt(s + 0x273f4, -480, 0, 240, 1);
  SetControlPositionAndRefresh(s + 0x2a5ac, 0, 0);
  MoveWidgetToAbsolutePositionAlt(s + 0x2a5ac, -960, 0, 480, 1);
  *(u8 **)(s + 0x25994) = (u8 *)static_cast<Parent *>((Scene *)s);
  RestartControlAnimation(s + 0x2593c, target_021e37bc[*(int *)(s + 0x2fb20)] - 15);
  MemberCallbackRecord cb = target_021e5540[49];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x259f0) = cb;
}
