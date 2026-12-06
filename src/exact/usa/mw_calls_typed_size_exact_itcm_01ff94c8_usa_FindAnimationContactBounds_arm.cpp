typedef unsigned char u8;
typedef unsigned long long Mask;
extern "C" int target_02030fec(u8 *, int);

struct AnimObject {
  u8 pad0[0x50];
  int frame;
  u8 pad54[0xb0 - 0x54];
  int right[4];
  int left[4];
  int top[4];
  int bottom[4];
  u8 padf0[0x8f0 - 0xf0];
  Mask rows[4][0x140];
};

extern "C" void itcm_01ff94c8_usa_FindAnimationContactBounds(AnimObject *object,
                                                             u8 *game) {
  int size = (target_02030fec(game, object->frame) + 1) * 16;
  for (int anim = 0; anim < 4; ++anim) {
    Mask *rows = object->rows[anim];
    for (object->top[anim] = 0; object->top[anim] < size; ++object->top[anim]) {
      if (rows[object->top[anim]])
        break;
    }
    for (object->bottom[anim] = 0; object->bottom[anim] < 64; ++object->bottom[anim]) {
      if (rows[size - object->bottom[anim] - 1])
        break;
    }
    Mask columns = 0;
    for (int y = 0; y < size; ++y)
      columns |= rows[y];
    Mask work = columns;
    for (object->left[anim] = 0; object->left[anim] < size; ++object->left[anim]) {
      if (columns & 1)
        break;
      columns >>= 1;
    }
    work = work << (64 - size);
    for (object->right[anim] = 0; object->right[anim] < size; ++object->right[anim]) {
      if (work & (1ULL << 63))
        break;
      work <<= 1;
    }
    if (size == object->top[anim]) {
      object->top[anim] = 0;
      object->bottom[anim] = 0;
      object->left[anim] = 0;
      object->right[anim] = 0;
    }
  }
}
