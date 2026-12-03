typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern Pair target_020bfc00, target_021ef7c0[];
void target_021e23e0(u8 *, u8 *), target_021e2548(u8 *, u8 *),
    target_021e26b0(u8 *, u8 *), target_0200f274(u8 *, int);
}

extern "C" void ov002_021e29a8_usa_ApplySelectedWidgetMode(u8 *scene,
                                                           u8 *widget) {
  *(Pair *)(widget + 180) = target_020bfc00;
  switch (*(int *)(scene + 0x2dc4c)) {
  case 5:
    target_021e23e0(scene, widget);
    break;
  case 6:
    target_021e2548(scene, widget);
    break;
  case 18:
    target_021e26b0(scene, widget);
    target_0200f274(scene + 0x21c9c, 90);
    Pair p = target_021ef7c0[22];
    p.v[1] -= 112;
    *(Pair *)(scene + 0x21d50) = p;
    break;
  }
}
