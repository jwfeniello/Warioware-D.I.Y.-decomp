/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorObjectPreview ov019_021eaa8c_usa_ToggleEditorObjectPreview
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define FillTileRect_02008ec0 target_02008ec0
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
struct View {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void update(int);
};
extern "C" {
extern Action target_0220b5e0[];
extern u8 target_021cad24[], target_021a0b20[], target_01ffe200[];
int ClampUnsigned_021e389c(int, int, int), ReadRuleBits(u8 *, int, int),
    RandomRangeInclusive_01ff80b4(u8 *, int, int);
void UpdateEditorObjectAnimationRecord(u8 *, u8 *, int),
    FillTileRect_02008ec0(u8 *, int, int, int, int, int),
    SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int);
}

extern "C" void ToggleEditorObjectPreview(u8 *s) {
  s32 mode;
  u8 *game;
  s32 image;
  u8 visible;

  if (*(s32 *)(s + 0xF7F4) >= 0x1E000) {
    mode = *(s32 *)(s + 0x2B730);
    switch (mode) {
    case 0x18:
      game = (*(u8 **)(target_021cad24 + 0xb2c));
      UpdateEditorObjectAnimationRecord(
          s + 0xFD10, game,
          ClampUnsigned_021e389c(
              ReadRuleBits((s + 0x2B770 + (*(s32 *)(s + 0x2B7E8) * 8)), 0xC,
                              4),
              0U, 0xEU));
      break;
    case 0x38:
      UpdateEditorObjectAnimationRecord(s + 0xFD10, (*(u8 **)(target_021cad24 + 0xb2c)),
                      *(s32 *)(s + 0x2B768));
      break;
    case 0x43:
      UpdateEditorObjectAnimationRecord(
          s + 0xFD10, (*(u8 **)(target_021cad24 + 0xb2c)),
          ReadRuleBits((s + 0x2B848 + *(s32 *)(s + 0x2B7E8)), 4, 4));
      break;
    }
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 0x18U, 0x10U, 0);
    if (*(u8 *)(s + 0xFE11) == 0) {
      visible = 1;
    } else {
      visible = 0;
    }
    *(u8 *)(s + 0xFE11) = visible;
    if (!(visible & 0xFF)) {
      image = 1;
    } else {
      image = 0;
    }
    SetEntryAnimation(s + 0xFBA0, 0, image);
    SetControlVisibility(s + 0xF7E8, 1);
    *(s32 *)(s + 0xF7F4) = 0;
    *(Binding *)(s + 0xf844) = static_cast<Binding>(target_0220b5e0[84]);
    ((View *)(s + 0xf7e8))->update(0);
  }
}
