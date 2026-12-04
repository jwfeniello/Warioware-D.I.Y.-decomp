typedef unsigned char u8;
struct Entry {
  int bank, slot;
};
struct Bank {
  int type, page, extra;
};
extern "C" {
extern u8 target_021a2d24[], target_021a5d24[];
int target_0202bff0(void *, void *, int, int, int);
void target_0202c1a4(void *, void *);
}
struct Scene {
  u8 pad[0xf360];
  Bank banks[10];
  u8 pad2[0x11388 - 0xf360 - 120];
  Entry entries[180];
};

extern "C" int ov007_021e2be8_usa_OpenSelectedRecordSlot(u8 *s, int index) {
  int page = ((Scene *)s)->entries[index].bank;
  int type = ((Scene *)s)->banks[page].type == 1;
  int slot = ((Scene *)s)->entries[index].slot;
  u8 *dst = target_021a5d24;
  s[0x11fb5] = 1;
  if (!target_0202bff0(target_021a2d24, dst, 1, type,
                       ((Scene *)s)->banks[page].page * 18 + slot))
    return 0;
  *(u8 **)(s + 0x11fb0) = dst;
  target_0202c1a4(target_021a2d24, dst);
  return 1;
}