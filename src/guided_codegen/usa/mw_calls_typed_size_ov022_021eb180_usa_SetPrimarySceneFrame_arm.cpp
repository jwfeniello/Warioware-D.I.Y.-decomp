typedef unsigned char u8;
struct Display {
  u8 pad[16];
  unsigned first;
  u8 pad2[0x124];
  unsigned second;
};
extern "C" {
extern Display target_020c94f4;
extern int target_021ed1c4[];
extern u8 target_021a0af8[];
void target_02008a28(int, int, int, int), target_02008fac(u8 *, int, u8 *);
}
extern "C" void ov022_021eb180_usa_SetPrimarySceneFrame(u8 *scene, int frame) {
  if (frame < 0) {
    target_020c94f4.first &= ~4;
    return;
  }
  target_020c94f4.first |= 4;
  target_02008a28(22, target_021ed1c4[frame], 0, 1);
  target_02008fac(target_021a0af8, 0, scene + 0x425c8 + frame * 20);
}
