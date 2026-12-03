typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern u8 target_021cad24[];
extern Pair target_021ef7c0[];
void target_0200ea20(u8 *, int), target_020463c0(u8 *, int, int, int),
    target_021e77a8(u8 *);
}

extern "C" void ov002_021e7668_usa_ShowSceneSelectionControls(u8 *scene) {
  target_021cad24[0xb08] = 1;
  target_0200ea20(scene + 0x3e8c, 1);
  Pair p = target_021ef7c0[41];
  p.v[1] -= 112;
  *(Pair *)(scene + 0x3e20) = p;
  target_0200ea20(scene + 0x3dc4, 1);
  scene[0x21d64] &= ~4;
  target_020463c0(scene + 0x21c9c, 1, 8, -1);
  target_021e77a8(scene);
}
