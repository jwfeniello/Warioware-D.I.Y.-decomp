/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureMenuWidgetGroups ov004_021e2938_usa_ConfigureMenuWidgetGroups
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetDefaultStateHandler_021ee618 target_021ee618
#define ConfigureMenuWidgetSpriteGroup target_021dedb0
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 pad[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
extern "C" {
extern u8 target_021ea7fc[];
extern u8 target_021ea87c[];
extern u8 target_021ed658[];
extern u8 target_021ed758[];
extern u8 target_021ed918[];
extern u8 target_021edad8[];
extern u8 target_021edc98[];
extern u8 target_021ede98[];
extern u8 target_021ee118[];
extern u8 SetDefaultStateHandler_021ee618[];
extern u8 target_021ee9d8[];
extern u8 target_021eedd8[];
extern u8 target_021ef298[];
extern u8 target_021efb18[];
void AttachSpriteWidgetToVector(u8 *, u8 *, u8 *, int, Parent *, int, int, int),
    ConfigureMenuWidgetSpriteGroup(u8 *, u8 *, u8 *, int, Parent *, int, int, int);
int AttachChildToVector_02010eb0(u8 *, u8 *);

}
#define P(o) (*(u8 **)(s + (o)))

struct MainBase {
  u8 bytes[4];
};
struct WidgetBase {
  int state;
};
struct WidgetEntry : MainBase, WidgetBase {};
struct MenuStorage {
  u8 gap14888[14884];
  WidgetEntry e14888;
  u8 gap16296[1400];
  WidgetEntry e16296;
  u8 gap146308[130004];
  WidgetEntry e146308;
  u8 gap146508[192];
  WidgetEntry e146508;
};

extern "C" void ConfigureMenuWidgetGroups(u8 *s) {
  AttachSpriteWidgetToVector(s + 0xF608, s + 0x101D8, target_021ede98, 0xA,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  ConfigureMenuWidgetSpriteGroup(s + 0xF6E0, s + 0x11038, target_021ea7fc, 2,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xF7B8, s + 0x11330, target_021ed758, 7,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xF890, s + 0x11D40, target_021ef298, 0x22,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xF968, s + 0x14E20, target_021ea87c, 4,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFA40, s + 0x153E0, target_021eedd8, 0x13,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFB18, s + 0x16F30, target_021ee9d8, 0x10,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFBF0, s + 0x18630, SetDefaultStateHandler_021ee618, 0xF,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFCC8, s + 0x19BC0, target_021edad8, 7,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFDA0, s + 0x1A5D0, target_021ee118, 0xA,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFE78, s + 0x1B430, target_021efb18, 0x4A,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0xFF50, s + 0x21E90, target_021edc98, 8,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0x10028, s + 0x22A10, target_021ed658, 4,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  AttachSpriteWidgetToVector(s + 0x10100, s + 0x22FD0, target_021ed918, 7,
                  (Parent *)(Scene *)s, *(int *)(s + 0x2c48),
                  *(int *)(s + 0x2c4c), 0);
  for (int i = 0; i < 4; ++i)
    *(u8 **)(s + i * 368 + 0x14e28) = s + 0x23b84;
  P(0x17388) = s + 0x23b84;
  P(0x1a018) = s + 0x23b84;
  P(0x198e8) = s + 0x23abc;
  P(0x19a58) = s + 0x23abc;
  for (int i = 0; i < 34; i++) {
    *(u8 **)(s + i * 368 + 73032) = s + 0x23abc;
    if (i >= 18 && i <= 21)
      (s + i * 368)[73212] = i - 18;
  }
  for (int i = 0; i < 10; i++) {
    *(u8 **)(s + i * 368 + 107992) = s + 0x23abc;
    if (i >= 6 && i <= 9)
      (s + i * 368)[108172] = i - 6;
  }
  for (int i = 2; i <= 10; i++)
    *(u8 **)(s + i * 368 + 0x18638) = s + 0x187a0;
  AttachChildToVector_02010eb0(s + 56, s + 62984);
  AttachChildToVector_02010eb0(s + 56, s + 63200);
  AttachChildToVector_02010eb0(s + 56, s + 63848);
  AttachChildToVector_02010eb0(s + 56, s + 63416);
  AttachChildToVector_02010eb0(s + 56, s + 64064);
  AttachChildToVector_02010eb0(s + 56, s + 64280);
  AttachChildToVector_02010eb0(s + 56, s + 64496);
  AttachChildToVector_02010eb0(s + 56, s + 64712);
  AttachChildToVector_02010eb0(s + 56, s + 64928);
  AttachChildToVector_02010eb0(s + 56, s + 65144);
  AttachChildToVector_02010eb0(s + 56, s + 65360);
  AttachChildToVector_02010eb0(s + 56, s + 65576);
  AttachChildToVector_02010eb0(s + 56, s + 65792);
  AttachChildToVector_02010eb0(s + 56, s + 63632);
  AttachChildToVector_02010eb0(s + 56, s + 146108);
  AttachChildToVector_02010eb0(s + 56, s + 146708);
  AttachChildToVector_02010eb0(s + 56, s + 146908);
  AttachChildToVector_02010eb0(s + 56, (u8 *)((unsigned)s + 146508));
  AttachChildToVector_02010eb0(s + 56, (u8 *)((unsigned)s + 146308));
  AttachChildToVector_02010eb0(s + 56, (u8 *)((unsigned)s + 16296));
  AttachChildToVector_02010eb0(s + 56, (u8 *)((unsigned)s + 14888));
  AttachChildToVector_02010eb0(s + 56, s + 412);
  AttachChildToVector_02010eb0(s + 56, s + 15288);
  AttachChildToVector_02010eb0(s + 56, s + 145888);
}