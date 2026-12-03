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

extern "C" void ov018_021e54a0_usa_SelectInstrumentPlaybackTab(u8 *s,
                                                               u8 *widget) {
  s32 tempo;
  s32 modeFlag;
  s8 active;

  target_02037bd4(s, widget, 0U, 1, 0);
  target_02037cf8(s, widget, 0, 0);
  *(Binding *)(widget + 0x6C) = static_cast<Binding>(target_02207820[106]);
  *(s32 *)(s + 0x2B740) = 1;
  if (*(s16 *)(s + 0x26C2) == 3) {
    target_021e973c(s);
    target_021e9834(s);
    target_0200ea20(s + 0x1A774, 1);
    target_0200ea20(s + 0x1A84C, 1);
    target_02011960(s + 0x1A9BC, 0, 0);
    *(s32 *)(s + 0x1AAB0) = 1;
    target_0200ea20(s + 0x1AC04, 1);
    tempo = target_020c0b60;
    if (tempo == -1) {
      tempo = 6;
    }
    *(s32 *)(s + 0x1AAB8) =
        target_020b3f68(((tempo * 0xA) + 0x3C) << 0xC, 0x78);
    target_0200906c(target_021a0ad0, 3, 1, 0x18U, 0x13U, s + 0x25C4, 3, 1);
    target_0200ea20(s + 0x1A3BC, 0);
    *(Binding *)(widget + 0x5C) = target_020bfc00;
    *(Binding *)(s + 0x94) = target_020bfc00;
  }
  *(u8 *)(s + 0x6520) = (u8)(*(u8 *)(s + 0x6520) & ~4);
  if (*(s16 *)(s + 0x26C2) == 3) {
    modeFlag = 6;
  } else if (target_021a2c40 == 1) {
    modeFlag = 3;
  } else {
    modeFlag = 0;
  }
  target_02011960(s + 0x64F4, 0, modeFlag + 1);
  target_0200ea20(s + 0x5E5C, 1);
  target_0200ea20(s + 0xA884, 1);
  target_021eb160(s);
  *(s32 *)(s + 0x65F0) = 0x2000;
  *(s32 *)(s + 0x6760) = 0x2000;
  if (*(s16 *)(s + 0x26C2) == 3) {
    target_020346e8(s + 0x2BE4C, -0x14);
    target_020183a4(s + 0x2BF78);
    target_0200620c(target_020ca010, 0x32, 1);
    *(u8 *)(target_021a2b3c + 5) = (u8)(*(u8 *)(target_021a2b3c + 5) | 0x20);
  }
  if (*(s32 *)(s + 0x2B740) != 1) {
    active = 1;
  } else {
    active = 0;
  }
  *(s8 *)(s + 0x2B72A) = active;
}
