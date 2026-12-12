/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorRotationPreview ov019_021ea0a4_usa_AdvanceEditorRotationPreview
#define ClampUnsigned_021e389c target_021e389c
#define ReadRuleBits target_0202d690
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define FillTileRect_02008ec0 target_02008ec0
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef signed char s8;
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

extern "C" void AdvanceEditorRotationPreview(u8 *s) {
  s32 operation;
  u32 mode;

  *(s32 *)(s + 0xF6B0) = 0;
  if (*(s32 *)(s + 0xF37C) >= 0x24000) {
    operation = *(s32 *)(s + 0x2B730);
    switch (operation) {
    case 0x37:
      *(s32 *)(s + 0x2B81C) = 0;
      *(s8 *)(s + 0xF7BC) = 1;
      *(s32 *)(s + 0xF7C8) = 0;
      break;
    case 0x28:
      mode = ClampUnsigned_021e389c(
          ReadRuleBits((*(s32 *)(s + 0x2B7EC) * 0xC) + (s + 0x2B7A0), 0x24,
                          2),
          0U, 2U);
      switch (mode) {
      case 2:
        *(s32 *)(s + 0x2B81C) = 0;
        break;
      case 0:
        *(s32 *)(s + 0x2B81C) =
            (u16)((ClampUnsigned_021e389c(
                       ReadRuleBits((*(s32 *)(s + 0x2B7EC) * 0xC) +
                                           (s + 0x2B7A0),
                                       0x3A, 4),
                       0U, 7U)
                   << 0xD) +
                  0xC000);
        break;
      case 1:
        *(s32 *)(s + 0x2B81C) =
            (u16)((RandomRangeInclusive_01ff80b4(target_01ffe200, 0, 7) << 0xD) + 0xC000);
        break;
      }
      break;
    }
    *(s32 *)(s + 0xF37C) = 0;
    *(Binding *)(s + 0xf3cc) = static_cast<Binding>(target_0220b5e0[38]);
    ((View *)(s + 0xf370))->update(0);
  }
}
