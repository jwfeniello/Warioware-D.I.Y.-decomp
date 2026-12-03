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
void target_0200136c(u8 *), target_02009380(u8 *, u8 *, int, int),
    target_0200ef44(u8 *, int, int), target_0200aa2c(u8 *, int),
    target_0200f084(u8 *, int, int, int, int),
    target_0200f274(u8 *, unsigned short);
}
struct First {
  u8 head[56];
};
struct Parent {
  u8 value;
};
struct Scene : First, Parent {};

extern "C" void ov008_021e2464_usa_StartRecordPanelSlide(u8 *s) {
  target_0200136c(target_021e63a4);
  target_02009380(target_021a0b20, target_021e6524, 0, 0);
  target_0200ef44(s + 0x257cc, 80, 104);
  target_0200aa2c(s + 0x25894, 120);
  ((Widget *)(s + 0x257cc))->set(0x4000);
  target_0200ef44(s + 0x273f4, 0, 0);
  target_0200f084(s + 0x273f4, -480, 0, 240, 1);
  target_0200ef44(s + 0x2a5ac, 0, 0);
  target_0200f084(s + 0x2a5ac, -960, 0, 480, 1);
  *(u8 **)(s + 0x25994) = (u8 *)static_cast<Parent *>((Scene *)s);
  target_0200f274(s + 0x2593c, target_021e37bc[*(int *)(s + 0x2fb20)] - 15);
  MemberCallbackRecord cb = target_021e5540[49];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x259f0) = cb;
}
