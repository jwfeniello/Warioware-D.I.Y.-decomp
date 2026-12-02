typedef unsigned char u8;
extern "C" {
void target_02095568(unsigned, void *, unsigned),
    target_020955c4(const void *, void *, unsigned);
int target_02030964(u8 *, int), target_02030fec(u8 *, int),
    target_0203127c(u8 *, int), target_02031458(u8 *, int, int),
    target_020310dc(u8 *, int, int, int);
u8 *target_02031498(u8 *, int, int, int);
}

extern "C" void main_02034190_usa_BuildObjectAnimationTiles(u8 *scene) {
  if (!(*(u8 **)(scene + 4)))
    return;
  target_02095568(0, (*(u8 **)(scene + 0x1178)), 0x8000);
  for (int object = 0; object < 15; object++) {
    if (target_02030964((*(u8 **)(scene + 4)), object)) {
      int format = target_02030fec((*(u8 **)(scene + 4)), object);
      unsigned size = target_0203127c((*(u8 **)(scene + 4)), object) << 7;
      for (int animation = 0; animation < 4; animation++) {
        int count = target_02031458((*(u8 **)(scene + 4)), object, animation);
        for (int frame = 0; frame < count; frame++) {
          int tile =
              target_020310dc((*(u8 **)(scene + 4)), object, animation, frame);
          u8 *src =
              target_02031498((*(u8 **)(scene + 4)), object, animation, frame);
          if (format == 2) {
            target_020955c4(
                src + 0x0, (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x0, 128);
            target_020955c4(src + 0xc0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x80,
                            128);
            target_020955c4(src + 0x180,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x100,
                            128);
            target_020955c4(src + 0x240,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x180,
                            128);
            target_020955c4(src + 0x80,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x200,
                            64);
            target_020955c4(src + 0x140,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x240,
                            64);
            target_020955c4(src + 0x200,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x280,
                            64);
            target_020955c4(src + 0x2c0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x2c0,
                            64);
            target_020955c4(src + 0x300,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x300,
                            128);
            target_020955c4(src + 0x3c0,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x380,
                            128);
            target_020955c4(src + 0x380,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x400,
                            64);
            target_020955c4(src + 0x440,
                            (*(u8 **)(scene + 0x1178)) + (tile << 7) + 0x440,
                            64);
          } else
            target_020955c4(src, (*(u8 **)(scene + 0x1178)) + (tile << 7),
                            size);
        }
      }
    }
  }
}
