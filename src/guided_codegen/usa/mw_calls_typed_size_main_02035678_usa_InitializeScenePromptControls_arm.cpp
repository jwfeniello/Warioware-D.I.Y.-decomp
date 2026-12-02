#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct ControlFlags {
  unsigned short low : 10, priority : 2, high : 4;
};
struct EnabledFlag {
  u8 active : 1;
};
struct Control {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void setup(u8 *, u8 *);
};
extern "C" {
extern u8 target_020c94f4[], target_020c1a88[], target_020c1a94[],
    target_020c1aa4[], target_020c1ab4[], target_020c1ac0[], target_020c173c[],
    target_020c177c[], target_020c17bc[], target_020c17fc[], target_020c167c[],
    target_020c16bc[], target_020c16fc[];
extern MemberCallbackRecord target_020bfc00, target_020c1478[];
void target_02035ad4(u8 *), target_0200136c(u8 *), target_02003b50(u8 *),
    target_02003e9c(u8 *), target_0200aff0(int, u8 *, int, int),
    target_02009380(u8 *, u8 *, int, int), target_020118bc(u8 *, int, int, int),
    target_0200ea20(u8 *, int), target_0200ef44(u8 *, int, int),
    target_0200f350(u8 *, int, int, u8 *, MemberCallbackRecord),
    target_0200d49c(u8 *), target_02010eb0(u8 *, u8 *);
int target_0200b288(u8 *, u8 *, int), target_0200b360(u8 *, u8 *, int);
}
struct PrimaryScene {
  u8 state[56];
};
struct SceneReceiver {
  u8 flags;
};
struct PromptScene : PrimaryScene, SceneReceiver {};

extern "C" void main_02035678_usa_InitializeScenePromptControls(u8 *s) {
  target_02035ad4(s);
  target_0200136c(target_020c1a88);
  int mainMode = *(int *)(target_020c94f4 + 12);
  int subMode = *(int *)(target_020c94f4 + 0x134);
  target_02003b50(target_020c94f4);
  *(int *)(target_020c94f4 + 12) = mainMode;
  *(int *)(target_020c94f4 + 0x134) = subMode;
  target_02003e9c(target_020c94f4);
  target_0200aff0(16, target_020c1a94, 0, 1);
  target_0200aff0(32, target_020c1a94, 0, 1);
  target_02009380(s + 0x238c, target_020c1aa4, 0, 0);
  *(int *)(s + 0x110) = target_0200b288(s + 0x118, target_020c1ab4, 0);
  *(int *)(s + 0x114) = target_0200b360(s + 0x11c, target_020c1ac0, 0);
  target_020118bc(s + 628, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 628))
      ->setup(target_020c173c,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 984))->priority = 3;
  target_0200ea20(s + 628, 0);
  target_020118bc(s + 996, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 996))
      ->setup(target_020c177c,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 1352))->priority = 3;
  target_0200ea20(s + 996, 0);
  target_020118bc(s + 1364, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 1364))
      ->setup(target_020c17bc,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 1720))->priority = 3;
  target_0200ea20(s + 1364, 0);
  target_020118bc(s + 1732, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 1732))
      ->setup(target_020c17fc,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 2088))->priority = 3;
  target_0200ea20(s + 1732, 0);
  target_020118bc(s + 2100, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 2100))
      ->setup(target_020c167c,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  target_0200ea20(s + 2100, 0);
  target_020118bc(s + 2468, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 2468))
      ->setup(target_020c16bc,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 2824))->priority = 3;
  target_0200ea20(s + 2468, 0);
  target_020118bc(s + 2836, *(int *)(s + 0x118), *(int *)(s + 0x11c), 0);
  ((Control *)(s + 2836))
      ->setup(target_020c16fc,
              (u8 *)static_cast<SceneReceiver *>((PromptScene *)s));
  ((ControlFlags *)(s + 3192))->priority = 3;
  target_0200ea20(s + 2836, 0);
  target_0200ef44(s + 0xc84, 0, 0);
  target_0200f350(s + 0xc84, 32, 8,
                  (u8 *)static_cast<SceneReceiver *>((PromptScene *)s),
                  target_020bfc00);
  *(MemberCallbackRecord *)(s + 0xce0) = target_020c1478[21];
  target_0200d49c(s + 0xca8);
  s[0xca4] |= 128;
  target_02010eb0(s + 0x19c, s + 628);
  target_02010eb0(s + 0x19c, s + 996);
  target_02010eb0(s + 0x19c, s + 1364);
  target_02010eb0(s + 0x19c, s + 1732);
  target_02010eb0(s + 0x19c, s + 2100);
  target_02010eb0(s + 0x19c, s + 2468);
  target_02010eb0(s + 0x19c, s + 2836);
  *(u8 **)(s + 0x1f4) = (u8 *)static_cast<SceneReceiver *>((PromptScene *)s);
  target_0200ea20(s + 0x19c, 0);
  ((EnabledFlag *)(s + 0x1bd))->active = 1;
}
