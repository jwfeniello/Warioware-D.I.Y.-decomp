typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern u8 target_021a2d24[], target_021cad24[], target_020c0b56;
extern int target_021a2c60;
extern Pair target_021ef7c0[];
void target_02037bd4(u8 *, int, int, int, int), target_0202d760(u8 *),
    target_0202c25c(u8 *), target_021e63c8(u8 *, Pair, int);
}

extern "C" void ov002_021e30ec_usa_StartMenuCursorAtDefaultPosition(u8 *scene,
                                                                    int arg) {
  target_02037bd4(scene, arg, 0, 1, 0);
  u8 *data = target_021a2d24 + 0x3000;
  if (data)
    target_0202d760(data);
  target_020c0b56 = 1;
  if (target_021a2c60 == 0 && target_021cad24[0xb08])
    target_0202c25c(target_021a2d24);
  Pair p = target_021ef7c0[120];
  p.v[1] -= 112;
  target_021e63c8(scene, p, 0);
}
