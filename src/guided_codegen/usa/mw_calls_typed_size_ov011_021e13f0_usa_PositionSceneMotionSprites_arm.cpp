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

extern "C" void ov011_021e13f0_usa_PositionSceneMotionSprites(u8 *s, int i,
                                                              int x, int y) {
  u8 *p = s + 0x1496c + i * 84;
  target_021e0318(s + 0x287c + (i + 6) * 368, x, y);
  target_021e0318(s + 0x287c + (i + 12) * 368, x, y);
  int type = *(int *)(p + 0x44);
  if (*(int *)(p + 0x50)) {
    *(int *)(p + 0x48) = x;
    *(int *)(p + 0x4c) = y + target_021e34fc[type];
  }
  target_021e0318(s + 0x287c + i * 368, *(int *)(p + 0x48), *(int *)(p + 0x4c));
}
