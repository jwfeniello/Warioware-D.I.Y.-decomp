/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetEditorToolbarSelection ov019_021e872c_usa_ResetEditorToolbarSelection
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseImageBuffer target_01ff8364
#define RebuildEditorObjectDrawList target_021fcaf0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern Action target_0220b5e0[];
extern u8 target_021a0ad0[], target_021a0b0c[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), ReleaseImageBuffer(u8 *),
    RebuildEditorObjectDrawList(u8 *), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int), SetAnimationActive(u8 *, int),
    FillTilemapRange(u8 *, int);
}

extern "C" void ResetEditorToolbarSelection(u8 *s,
                                                               u8 *selected) {
  ActivateButtonAndPlaySound(s, selected, 0, 1, 0);
  for (int i = 0; i < 15; ++i)
    ReleaseImageBuffer(s + 0x25f0 + i * 40);
  RebuildEditorObjectDrawList(s);
  *(int *)(s + 0x2b768) = -1;
  *(int *)(s + 0x2b814) = -1;
  s[0x58] |= 128;
  SetControlVisibility(s + 0x21678, 0);
  MoveWidgetToAbsolutePositionAlt(s + 0x21678, 0, 0, 8, 4);
  *(Binding *)(s + 0x2172c) = static_cast<Binding>(target_0220b5e0[100]);
  SetControlVisibility(s + 0x22f28, 0);
  SetAnimationActive(s + 0xc84, 0);
  if (selected == s + 0x5308)
    SetAnimationActive(s + 0x5478, 0);
  else
    SetAnimationActive(s + 0x5308, 0);
  SetAnimationActive(s + 0x2ac8, 1);
  SetAnimationActive(s + 0x2c38, 1);
  SetAnimationActive(s + 0x3088, 1);
  SetAnimationActive(s + 0x31f8, 1);
  SetAnimationActive(s + 0x2f18, 0);
  SetAnimationActive(s + 0x4bd8, 1);
  SetAnimationActive(s + 0x4d48, 1);
  SetAnimationActive(s + 0x4eb8, 1);
  SetAnimationActive(s + 0x55e8, 1);
  FillTilemapRange(target_021a0ad0, 0);
  FillTilemapRange(target_021a0b0c, 0);
}
