typedef unsigned char u8;
typedef unsigned long long Mask;
extern "C" {
u8 *target_020314c0(u8 *, int, int, int);
int target_02030fec(u8 *, int);
}

extern "C" void itcm_01ff9260_usa_BuildFrameContactMask(u8 *object, u8 *game,
                                                        int anim, int frame) {
  Mask *rows = (Mask *)(object + 0xf0 + anim * 0xa00 + frame * 512);
  for (int i = 0; i < 64; ++i)
    rows[i] = 0;
  u8 *pixels = target_020314c0(game, *(int *)(object + 0x50), anim, frame);
  if (!pixels)
    return;
  int tiles = (target_02030fec(game, *(int *)(object + 0x50)) + 1) * 2;
  for (int y = 0; y < tiles; ++y) {
    for (int x = 0; x < tiles; ++x) {
      u8 *p = pixels + 32 * (x + y * tiles);
      for (int line = 0; line < 8; ++line) {
        u8 *out = (u8 *)&rows[y * 8 + line] + x;
        if (p[0] & 15)
          *out |= 1;
        if (p[0] & 240)
          *out |= 2;
        if (p[1] & 15)
          *out |= 4;
        if (p[1] & 240)
          *out |= 8;
        if (p[2] & 15)
          *out |= 16;
        if (p[2] & 240)
          *out |= 32;
        if (p[3] & 15)
          *out |= 64;
        if (p[3] & 240)
          *out |= 128;
        p += 4;
      }
    }
  }
}
