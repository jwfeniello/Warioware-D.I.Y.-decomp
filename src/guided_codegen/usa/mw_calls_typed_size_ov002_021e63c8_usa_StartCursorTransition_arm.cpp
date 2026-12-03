typedef unsigned char u8;
typedef unsigned short u16;
struct Pair {
  int v[2];
};
struct Flags {
  u8 enabled : 1, other : 7;
};
extern "C" {
extern u8 target_020c0b56, target_020ca010[], target_0219f010[];
void target_02012198(u8 *, int, int, int, int), target_02005f8c(u8 *, int);
}

extern "C" void ov002_021e63c8_usa_StartCursorTransition(u8 *scene, Pair point,
                                                         int duration) {
  ((Flags *)(scene + 0x59))->enabled = 1;
  scene[0x58] |= 128;
  if (!duration)
    duration = 16;
  *(u16 *)(scene + 0x2dc50) = duration;
  target_02012198(scene + 0x2208c, 2, *(u16 *)(scene + 0x2dc50), 8, 1);
  *(Pair *)(scene + 0x22140) = point;
  if (target_020c0b56)
    target_02005f8c(target_020ca010, 16);
  target_0219f010[0xd3] = 0;
}
