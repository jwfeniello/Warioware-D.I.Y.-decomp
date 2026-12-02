
typedef unsigned char u8;
struct SaveState {
  u8 pad[0xb54];
  int slot;
};
extern "C" {
extern SaveState target_021cad24;
extern u8 target_021a2d24[], target_021a5d24[], target_021e8078[],
    target_020ca010[], *target_021a2c54;
extern int target_021a2c38, target_021a2c78, target_021a2cac, *target_020c0b74,
    target_021e7610[];
void target_0202be60(u8 *, u8 *, int, int, int), target_0200136c(u8 *),
    target_0202bcd0(u8 *, u8 *, int, int), target_01ff9d5c(u8 *),
    target_02039bd8(u8 *, u8 *, int, int, int, int),
    target_02033aa0(u8 *, u8 *, int), target_0203416c(u8 *),
    target_02034190(u8 *), target_02005fb0(u8 *, int, int),
    target_020123a0(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    u8 *, int, int, int);
int target_020315e4(u8 *);
}
extern "C" void ov020_021e490c_usa_LoadRoundSceneData(u8 *self) {
  switch (target_021a2c38) {
  case 0:
  case 1:
  case 3:
  case 5:
  case 6:
  case 7:
  case 11:
    break;
  case 2:
  case 10:
    target_0202be60(target_021a2d24, target_021a5d24, 0,
                    *(int *)(self + 0x411b8), *(int *)(self + 0x411bc));
    break;
  case 8:
    target_0202be60(target_021a2d24, target_021a5d24, 0, 8,
                    target_021cad24.slot);
    break;
  case 9:
    target_0202be60(target_021a2d24, target_021a5d24, 0, 9,
                    target_021cad24.slot);
    break;
  case 4:
    target_0200136c(target_021e8078);
    target_0202bcd0(
        target_021a2d24, target_021a5d24, 0,
        target_020c0b74[*(int *)(self + 0x411f8) % target_021a2cac]);
    break;
  }
  *(u8 **)(self + 0xd640) = target_021a2c54;
  switch (target_021a2c38) {
  case 2:
    if (target_021a2c78 == 20)
      self[0xd684] = 1;
    break;
  }
  *(u8 **)(self + 0xd644) = self + 0x3f824;
  target_01ff9d5c(self + 0xd640);
  self[0xd665] = 1;
  self[0xd664] = target_021a2c54[0xe605] == 2 || self[0x409b1];
  *(int *)(self + 0x41200) = target_021e7610[target_021a2c54[0xe605]];
  *(int *)(self + 0x411ec) = *(int *)(self + 0x411e4);
  target_02039bd8(self + 0x2abc, self + 0x41224,
                  target_020315e4(target_021a2c54), 0, 9, 0);
  target_02033aa0(self + 0x3f824, target_021a2c54, 24);
  target_0203416c(self + 0x3f824);
  target_02034190(self + 0x3f824);
  u8 *first = target_021a2c54;
  first[0x34] = 0;
  u8 *second = target_021a2c54;
  second[0x5a] = 0;
  target_020123a0(self + 0xc9a4, *(int *)(self + 0x24e0), 640, 13, 15, 2, 32,
                  16, 16, first + 0x1c, 1, self + 0x41224, 1, 0, 1);
  target_020123a0(self + 0xca80, *(int *)(self + 0x24e0), 640, 25, 15, 2, 32,
                  16, 16, second + 0x48, 1, self + 0x41224, 1, 1, 1);
  if (target_021a2c38 == 2 && target_021a2c78 == 1) {
    int n = *(int *)(self + 0x4120c) % 13;
    target_02005fb0(target_020ca010, 1 + (n & 1), 38 + n);
  }
}
