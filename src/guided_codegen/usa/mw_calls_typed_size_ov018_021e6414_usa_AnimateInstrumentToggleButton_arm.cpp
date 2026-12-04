typedef unsigned char u8;
typedef unsigned short u16;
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
extern u8 target_020c0544[], target_020c0588[];
u8 *target_020b6384(u8 *, u8 *, u8 *, int);
void target_02005ba4(u8 *, int), target_0200d814(u8 *),
    target_0200d78c(u8 *, int, int, int, int, int, int),
    target_02037cf8(u8 *, u8 *, int, int);
u8 *target_02088374(u8 *, int);
int target_0204f2b4(u8 *);
}

extern "C" void ov018_021e6414_usa_AnimateInstrumentToggleButton(u8 *scene,
                                                                 u8 *control) {
  int firstDuration;
  int totalDuration;
  u8 *button;
  button = control;
  if (button)
    button = target_020b6384(control, target_020c0544, target_020c0588, -1);
  if (!scene[0x2b760]) {
    target_02005ba4(scene + 0x2347c, 3);
    u16 firstFrameCount =
        target_0204f2b4(target_02088374(*(u8 **)(scene + 0x24d4), 180));
    button[44] &= ~1;
    target_0200d814(button + 36);
    target_0200d78c(button + 36, 0, 180, 0, 0, 0, 1);
    target_0200d78c(button + 36, (u16)firstFrameCount, 174, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[34]);
    target_02037cf8(scene, control, 0, 0);
  } else if (!scene[0x2b761]) {
    scene[0x2b761] = 1;
    firstDuration =
        target_0204f2b4(target_02088374(*(u8 **)(scene + 0x24d4), 178));
    totalDuration =
        firstDuration +
        target_0204f2b4(target_02088374(*(u8 **)(scene + 0x24d4), 177));
    button[44] &= ~1;
    target_0200d814(button + 36);
    target_0200d78c(button + 36, 0, 178, 0, 0, 0, 1);
    target_0200d78c(button + 36, (u16)firstDuration, 177, 0, 0, 0, 9);
    target_0200d78c(button + 36, (u16)totalDuration, -1, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[33]);
    target_02005ba4(scene + 0x2347c, 17);
  } else {
    scene[0x2b761] = 0;
    int firstFrameCount =
        target_0204f2b4(target_02088374(*(u8 **)(scene + 0x24d4), 179));
    int endFrame =
        firstFrameCount +
        target_0204f2b4(target_02088374(*(u8 **)(scene + 0x24d4), 176));
    button[44] &= ~1;
    target_0200d814(button + 36);
    target_0200d78c(button + 36, 0, 179, 0, 0, 0, 1);
    target_0200d78c(button + 36, (u16)firstFrameCount, 176, 0, 0, 0, 9);
    target_0200d78c(button + 36, (u16)endFrame, -1, 0, 0, 0, 9);
    *(Binding *)(button + 164) = static_cast<Binding>(target_02207820[32]);
    target_02005ba4(scene + 0x2347c, 18);
  }
  scene[88] |= 128;
}
