typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern Action target_02207820[];
extern Binding target_020bfc00;
extern int target_021a2c40, target_020c0b60;
extern u8 target_021a0ad0[], target_020ca010[], target_021a2b3c[];
int target_020b3f68(int, int);
void target_02037bd4(u8 *, u8 *, int, int, int),
    target_02037cf8(u8 *, u8 *, int, int), target_02011960(u8 *, int, int),
    target_020346e8(u8 *, int),
    target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_0200ea20(u8 *, int), target_021eb160(u8 *), target_021ebda8(u8 *),
    target_020183dc(u8 *), target_0200620c(u8 *, int, int),
    target_021e973c(u8 *), target_021e9834(u8 *), target_020183a4(u8 *);
}

extern "C" void ov018_021e5240_usa_SelectInstrumentEditingTab(u8 *s,
                                                              u8 *widget) {
  s32 tempo;
  s32 selected;
  s32 tabImage;
  s32 index;
  s8 modeFlag;

  target_02037bd4(s, widget, 0U, 1, 0);
  if (*(s16 *)(s + 0x26C2) == 3) {
    selected = 1;
  } else {
    selected = 0;
  }
  target_02037cf8(s, widget, selected, 0);
  target_02011960(s + 0x4644, 2, 0);
  *(Binding *)(s + 0x46B0) = static_cast<Binding>(target_02207820[109]);
  tempo = 0;
  *(s32 *)(s + 0x2B740) = 0;
  if (*(s16 *)(s + 0x26C2) == 3) {
    tempo = -0x14;
  }
  target_020346e8(s + 0x2BE4C, tempo);
  *(u8 *)(s + 0x2700) = (u8)((*(u8 *)(s + 0x2700) & ~1) | 1);
  *(u8 *)(s + 0x2874) = (u8)((*(u8 *)(s + 0x2874) & ~1) | 1);
  *(u8 *)(s + 0x29E8) = (u8)((*(u8 *)(s + 0x29E8) & ~1) | 1);
  if (*(s16 *)(s + 0x26C2) == 3) {
    target_0200906c(target_021a0ad0, 3, 1, 0x18U, 0x13U, s + 0x25C4, 3, 1);
    target_0200ea20(s + 0x1A3BC, 1);
    target_0200ea20(s + 0x1A774, 0);
    target_0200ea20(s + 0x1AB2C, 0);
  }
  if (*(s16 *)(s + 0x26C2) == 3) {
    tabImage = 6;
  } else if (target_021a2c40 == 1) {
    tabImage = 3;
  } else {
    tabImage = 0;
  }
  target_02011960(s + 0x64F4, 0, tabImage);
  *(u8 *)(s + 0x6520) = (u8)(*(u8 *)(s + 0x6520) | 4);
  target_0200ea20(s + 0x5E5C, 0);
  target_0200ea20(s + 0xA884, 0);
  target_021eb160(s);
  index = 0;
  *(s32 *)(s + 0x65F0) = 0x1000;
  do {
    target_0200ea20((((index + 0x2C) * 0x170) + (s + 0x6214)), 0);
    index += 1;
  } while (index < 5);
  target_021ebda8(s);
  target_020183dc(s + 0x2BF78);
  target_0200620c(target_020ca010, 0x7F, 1);
  *(u8 *)(target_021a2b3c + 5) = (u8)(*(u8 *)(target_021a2b3c + 5) & ~0x20);
  if (*(s32 *)(s + 0x2B740) != 1) {
    modeFlag = 1;
  } else {
    modeFlag = 0;
  }
  *(s8 *)(s + 0x2B72A) = modeFlag;
}
