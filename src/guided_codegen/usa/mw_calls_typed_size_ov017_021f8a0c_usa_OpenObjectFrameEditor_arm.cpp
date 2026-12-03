typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021a2760[];
extern int target_021a2c64, target_021a2ba0, target_020c94f4[];
int target_0203127c(u8 *, int), target_02030fec(u8 *, int),
    target_0203135c(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_021fd148(u8 *, int, int), target_021fdd2c(u8 *, int, int, int),
    target_021ff4e0(u8 *, int), target_021fe188(u8 *),
    target_021fefd0(u8 *, int, int), target_021ff044(u8 *, int, int, int),
    target_021ff0c4(u8 *, int, int, int, int), target_021ff348(u8 *, int),
    target_021fefa4(u8 *, int), target_0200e4a4(u8 *),
    target_0200f084(u8 *, int, int, int, int), target_020176c4(u8 *, u8 *),
    target_02012198(u8 *, int, int, int, int);
}

extern "C" void ov017_021f8a0c_usa_OpenObjectFrameEditor(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  *(int *)(scene + 0xfbcc) = target_0203127c(*owner, target_021a2c64);
  target_021fd148(scene, target_021a2c64, target_021a2ba0);
  int size = target_02030fec(*owner, target_021a2c64);
  *(int *)(scene + 0xfbd4) = target_021a2c64;
  target_021fdd2c(scene, size, 0, 0);
  target_021ff4e0(scene, size);
  target_021fe188(scene);
  target_021fefd0(scene, 1, 0);
  target_021ff044(scene, 0, 1, 1);
  target_021ff0c4(scene, 0, 1, 1, 0);
  target_021ff348(scene, target_0203135c(*owner));
  target_021fefa4(scene, 0);
  target_0200e4a4(scene + 0xc84);
  target_0200f084(scene + 0xa918, 0, 0, 8, 4);
  target_020176c4(scene + 0x22e4, target_0200c3cc(target_021a2760, 0x110000));
  if (target_020c94f4[3])
    target_02012198(scene + 0xf7d8, 1, 16, 1, 1);
}
