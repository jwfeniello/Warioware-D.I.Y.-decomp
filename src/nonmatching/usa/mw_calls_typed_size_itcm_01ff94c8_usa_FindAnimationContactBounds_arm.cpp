typedef unsigned char u8;
typedef unsigned long long Mask;
extern "C" int target_02030fec(u8 *, int);

extern "C" void itcm_01ff94c8_usa_FindAnimationContactBounds(u8 *object,
                                                             u8 *game) {
  int size = (target_02030fec(game, *(int *)(object + 0x50)) + 1) * 16;
  for (int anim = 0; anim < 4; ++anim) {
    Mask *rows = (Mask *)(object + 0x8f0 + anim * 0xa00);
    int *top = (int *)(object + 0xd0) + anim,
        *bottom = (int *)(object + 0xe0) + anim,
        *left = (int *)(object + 0xc0) + anim,
        *right = (int *)(object + 0xb0) + anim;
    for (*top = 0; *top < size; ++*top) {
      if (rows[*top])
        break;
    }
    for (*bottom = 0; *bottom < 64; ++*bottom) {
      if (rows[size - 1 - *bottom])
        break;
    }
    Mask columns = 0;
    for (int y = 0; y < size; ++y)
      columns |= rows[y];
    Mask work = columns;
    for (*left = 0; *left < size; ++*left) {
      if (work & 1)
        break;
      work >>= 1;
    }
    work = columns << (64 - size);
    for (*right = 0; *right < size; ++*right) {
      if (work & (1ULL << 63))
        break;
      work <<= 1;
    }
    if (*top == size) {
      *top = 0;
      *bottom = 0;
      *left = 0;
      *right = 0;
    }
  }
}