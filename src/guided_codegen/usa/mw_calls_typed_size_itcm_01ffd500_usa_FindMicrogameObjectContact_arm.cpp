typedef unsigned char u8;
typedef unsigned short u16;
struct Object {
  u8 prefix[8];
  int x, y;
  u8 pad[0x2a14 - 16];
};
extern "C" {
int target_02030964(u8 *, int), target_01ff97f0(Object *, u8 *, Object *, int);
}

extern "C" int itcm_01ffd500_usa_FindMicrogameObjectContact(u8 *runtime,
                                                            int object,
                                                            int *found) {
  int mask = 1 << object;
  Object *objects = (Object *)(runtime + 0x50);
  Object *subject = &objects[object];
  for (int i = 0; i < 15; ++i) {
    if (*(u16 *)(runtime + 2 * i + 0x2777c) & mask)
      continue;
    if (!target_02030964(*(u8 **)runtime, i))
      continue;
    Object *other = &objects[i];
    if (other->x == 0x10000000 || other->y == 0x10000000)
      continue;
    if (target_01ff97f0(subject, *(u8 **)runtime, other, 0)) {
      if (found)
        *found = i;
      return 1;
    }
  }
  return 0;
}
