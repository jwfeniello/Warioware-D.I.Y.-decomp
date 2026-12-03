typedef unsigned char u8;
struct Owner {
  u8 pad[0xb2c];
  u8 *save;
};
struct Flags {
  unsigned short low : 10, priority : 2, high : 4;
};
extern "C" {
extern Owner target_021cad24;
extern int target_020c94f4[], target_021a2cb0, target_021a2ca4;
void target_0200ea20(u8 *, int), target_01ff87cc(u8 *, int, int);
int target_0200aa84(u8 *);
void target_021e9b10(u8 *);
void target_021e7150(u8 *);
void target_021e74ec(u8 *);
void target_021e7594(u8 *);
void target_021e787c(u8 *);
void target_021e7b80(u8 *);
void target_021e7c8c(u8 *);
void target_021e8c5c(u8 *);
void target_021e8370(u8 *, int);
void target_021e9280(u8 *, int);
void target_021e9324(u8 *, int);
void target_021e2acc(u8 *, int);
}
struct Slot {
  u8 pad[0x164];
  Flags flags;
  u8 rest[14];
};

extern "C" void ov012_021e9884_usa_RefreshCreationModeScreen(u8 *scene) {
  *(int *)(scene + 0x1e824) = target_021cad24.save[0xe605];
  for (int i = 0; i < 4; i++) {
    u8 priority = i == target_021a2cb0 ? 0 : 1;
    ((Slot *)(scene + 0x297c))[i].flags.priority = priority;
  }
  target_021e9b10(scene);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
  case 2:
    target_020c94f4[76] = 0;
    target_020c94f4[98] = 5;
    break;
  case 1:
    target_020c94f4[76] = 0;
    target_020c94f4[98] = 1;
    break;
  }
  target_021e7150(scene);
  switch (*(short *)(scene + 0x296a)) {
  case 2:
    target_021e74ec(scene);
    break;
  case 3:
    target_021e7594(scene);
    break;
  }
  target_021e787c(scene);
  target_021e7b80(scene);
  target_021e7c8c(scene);
  target_021e8370(scene, 1);
  target_021e9280(scene, 1);
  target_021e9324(scene, 1);
  target_021e8c5c(scene);
  target_021e2acc(scene, 0);
  target_0200ea20(scene + 39076, *(short *)(scene + 0x296a) == 0);
  target_0200ea20(scene + 68100, *(short *)(scene + 0x296a) == 1);
  target_0200ea20(scene + 96412, *(short *)(scene + 0x296a) == 2);
  target_0200ea20(scene + 121780,
                  *(short *)(scene + 0x296a) == 2 && target_021a2ca4 == 1);
  target_0200ea20(scene + 97732, *(short *)(scene + 0x296a) == 3);
  target_0200ea20(scene + 0x182ec, 0);
  switch (*(short *)(scene + 0x296a)) {
  case 0:
    target_01ff87cc(scene + 0x25f0, 24, target_0200aa84(scene + 0x17a3c) << 7);
    break;
  case 2:
    target_01ff87cc(scene + 0x2618, 24, target_0200aa84(scene + 0x17a3c) << 7);
    break;
  }
}
