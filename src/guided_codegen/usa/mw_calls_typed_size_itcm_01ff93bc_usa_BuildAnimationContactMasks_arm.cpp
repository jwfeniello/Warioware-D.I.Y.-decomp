typedef unsigned char u8;
typedef unsigned long long Mask;
struct Row {
  unsigned left, right;
};
extern "C" void target_01ff9260(u8 *, u8 *, int, int);

extern "C" void itcm_01ff93bc_usa_BuildAnimationContactMasks(u8 *object,
                                                             u8 *game) {
  for (int anim = 0; anim < 4; ++anim) {
    for (int frame = 0; frame < 4; ++frame)
      target_01ff9260(object, game, anim, frame);
    u8 *base = object + anim * 0xa00;
    for (int i = 0; i < 64; ++i) {
      (*(Mask *)(base + i * 8 + 0x8f0)) = (*(Mask *)(base + i * 8 + 0xf0));
    }
    for (int i = 0; i < 64; ++i) {
      (*(Mask *)(base + i * 8 + 0x8f0)) |= (*(Mask *)(base + i * 8 + 0x2f0));
    }
    for (int i = 0; i < 64; ++i) {
      (*(Mask *)(base + i * 8 + 0x8f0)) |= (*(Mask *)(base + i * 8 + 0x4f0));
    }
    for (int i = 0; i < 64; ++i) {
      (*(Mask *)(base + i * 8 + 0x8f0)) |= (*(Mask *)(base + i * 8 + 0x6f0));
    }
  }
}
