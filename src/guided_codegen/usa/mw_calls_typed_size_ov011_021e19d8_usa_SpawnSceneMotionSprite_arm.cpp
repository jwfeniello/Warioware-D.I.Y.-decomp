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
  u8 before[0xda64];
  Sprite items[48];
};
struct Events {
  u8 prefix[0x14b94];
  Event entries[6];
};

extern "C" void ov011_021e19d8_usa_SpawnSceneMotionSprite(u8 *s, short x,
                                                          short y) {
  u8 *p = s + 0xda64 + *(int *)(s + 0x14bf4) * 368;
  *(short *)(p + 20) = x;
  *(short *)(p + 22) = y;
  target_0200ea20(s + 0xda64 + *(int *)(s + 0x14bf4) * 368, 1);
  target_0200aa2c(((Sprite *)(s + 0xda64))[*(int *)(s + 0x14bf4)].animation,
                  38);
  if (++*(int *)(s + 0x14bf4) >= 48)
    *(int *)(s + 0x14bf4) = 0;
}
