typedef unsigned char u8;
struct Point {
  int v[2];
};
extern "C" {
extern int target_021a2bdc, target_020c94f4[];
extern Point target_020bfc00, target_021ef7c0[];
extern u8 target_021a0ad0[], target_021a0b0c[], target_021a0af8[];
void target_01ff87fc(u8 *, int, int, int, int),
    target_02008fac(u8 *, int, u8 *), target_021eb2c8(u8 *, int, int, int),
    target_0200ea20(u8 *, int), target_0200ee2c(u8 *, int),
    target_021e9c2c(u8 *, int, int, Point),
    target_02037bd4(u8 *, int, int, int, int), target_021e647c(u8 *, int, int),
    target_0200f274(u8 *, int);
}

extern "C" void ov002_021e3198_usa_OpenMenuEntryLayer(u8 *scene, int event) {
  u8 *layer = target_021a0ad0 + 60;
  target_01ff87fc(scene + 0x2598 + 40 * target_021a2bdc, 23, 0, 0, 16384);
  target_01ff87fc(scene + 0x2598 + 40 * target_021a2bdc, 22, 0, 0, 16384);
  target_02008fac(layer, 0, scene + 0x26b0 + 20 * target_021a2bdc);
  target_02008fac(target_021a0af8, 0, layer);
  target_020c94f4[4] &= ~4;
  target_020c94f4[4] |= 8;
  target_021eb2c8(scene, 4096, 2048, 1);
  target_0200ea20(scene + 0x3e8c, 0);
  target_0200ee2c(scene + 0x1034c, 0);
  target_021e9c2c(scene, 1, target_021a2bdc != 3 ? 2 : 3, target_020bfc00);
  target_02037bd4(scene, event, 0, 1, 0);
  target_021e647c(scene, 2, 0);
  target_0200f274(scene + 56, 8);
  Point pos = target_021ef7c0[101];
  pos.v[1] -= 112;
  *(Point *)(scene + 236) = pos;
}
