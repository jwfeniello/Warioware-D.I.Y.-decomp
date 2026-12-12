/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshCategoryTabVisuals ov015_021dfb9c_usa_RefreshCategoryTabVisuals
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define UpdateRuleFrameControlVisibility target_021e1954
#define GetMessageString target_0200c3cc
#define gBgLayers target_021a0ad0
#define LoadTileResourceAt target_02008fac
#define SetAnimationCallback target_0200ee5c
#define ResetScrollState target_02017330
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
struct SpriteAttr {
  unsigned short low : 10, mode : 2, high : 4;
};
struct Tab {
  u8 data[372];
};
extern "C" {
extern Action target_021e3040[];
extern int target_021a2c30;
extern u8 gBgLayers[], gMessageBank[];
void LoadTileResourceAt(u8 *, int, u8 *), SetControlVisibility(u8 *, int),
    UpdateRuleFrameControlVisibility(u8 *), SetAnimationCallback(u8 *, int, Binding),
    ResetScrollState(u8 *);
u8 *GetMessageString(u8 *, int);
}

extern "C" void RefreshCategoryTabVisuals(u8 *s) {
  target_021a2c30 = *(short *)(s + 0x1268a);
  for (int i = 0; i < 2; ++i) {
    int mode;
    if (i != target_021a2c30)
      mode = 1;
    else
      mode = 0;
    ((SpriteAttr *)(((u8 *)((Tab *)(s + 0x1269c))[i].data) + 0x164))->mode =
        (u8)mode;
  }
  LoadTileResourceAt(gBgLayers, 0, s + 0x12570 + target_021a2c30 * 20);
  switch (target_021a2c30) {
  case 0:
    SetControlVisibility(s + 0x13e24, 1);
    SetControlVisibility(s + 0x1576c, 0);
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 3473408);
    UpdateRuleFrameControlVisibility(s);
    break;
  case 1:
    SetControlVisibility(s + 0x13e24, 0);
    SetControlVisibility(s + 0x1576c, 1);
    *(u8 **)(s + 0x2324) = GetMessageString(gMessageBank, 3473409);
    UpdateRuleFrameControlVisibility(s);
    break;
  }
  SetAnimationCallback(s + 0x133d4, 0, static_cast<Binding>(target_021e3040[2]));
  ResetScrollState(s + 0x22e4);
  s[0x2334] = 1;
}
