typedef unsigned char u8;
struct Slot {
  int state, timer;
  u8 data[76];
};
struct Event {
  u8 active, pad[3];
  int x, y, frame;
};
extern "C" {
extern int target_021e34fc[];
extern u8 target_01ffe200[];
void target_021e0318(u8 *, short, short), target_0200ea20(u8 *, int),
    target_0200aa2c(u8 *, int), target_021e17ac(u8 *, short, short, int);
int target_01ff80b4(u8 *, int, int);
}
struct Sprite {
  u8 head[200];
  u8 animation[168];
};
struct Pool {
  u8 before[0x4334];
  Sprite items[48];
};
struct Events {
  u8 prefix[0x14b94];
  Event entries[6];
};

extern "C" {
void target_02005ba4(u8 *, int), target_0208c3d0(u8 *, int, int);
}

extern "C" void ov011_021e17ac_usa_SpawnSceneMotionEffect(u8 *s, short x,
                                                          short y,
                                                          int special) {
  u8 *p = s + 0x4334 + *(int *)(s + 0x14b90) * 368;
  *(short *)(p + 20) = x;
  *(short *)(p + 22) = y;
  target_0200ea20(s + 0x4334 + *(int *)(s + 0x14b90) * 368, 1);
  target_0200aa2c(((Sprite *)(s + 0x4334))[*(int *)(s + 0x14b90)].animation,
                  37);
  if (++*(int *)(s + 0x14b90) >= 48)
    *(int *)(s + 0x14b90) = 0;
  if (s[0x150bd])
    target_02005ba4(s + 0x150c0, 323);
  else if (special)
    target_02005ba4(s + 0x150c0, 320);
  else
    target_02005ba4(s + 0x150c0, 318);
  int pan = x - 128;
  if (pan < -128)
    pan = -128;
  if (pan > 127)
    pan = 127;
  target_0208c3d0(s + 0x150c0, 65535, pan);
}
