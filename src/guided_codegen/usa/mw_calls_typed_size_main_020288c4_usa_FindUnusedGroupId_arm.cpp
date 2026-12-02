typedef unsigned char u8;
typedef unsigned short u16;
struct SlotStorage {
  u8 reserved[0x6e0];
  u16 entry;
};
extern "C" int target_0202a448(u8 *, int, int);
struct Slots {
  u8 head[0x6d4];
  u16 pairs[3][2];
  u16 primary[3][91];
  u8 unused[60];
  u16 extra[3][3];
};

extern "C" int main_020288c4_usa_FindUnusedGroupId(u8 *data, int group) {
  for (int id = 0; id < 128; ++id) {
    for (int i = 0; i < 2; ++i)
      if (((((Slots *)data)->pairs[group][i]) & 0xf000) == 0 &&
          id == (((((Slots *)data)->pairs[group][i]) & 255) - 1))
        goto inUse;
    for (int i = 0; i < 91; ++i)
      if (((((Slots *)data)->primary[group][i]) & 0xf000) == 0 &&
          id == (((((Slots *)data)->primary[group][i]) & 255) - 1))
        goto inUse;
    for (int i = 0; i < 30; ++i)
      if (((target_0202a448(data, group, i)) & 0xf000) == 0 &&
          id == (((target_0202a448(data, group, i)) & 255) - 1))
        goto inUse;
    for (int i = 0; i < 3; ++i)
      if (((((Slots *)data)->extra[group][i]) & 0xf000) == 0 &&
          id == (((((Slots *)data)->extra[group][i]) & 255) - 1))
        goto inUse;
    return id;
  inUse:;
  }
  return -1;
}
