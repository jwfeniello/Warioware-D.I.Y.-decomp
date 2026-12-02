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

extern "C" void main_020289f0_usa_FillEmptyGroupSlots(u8 *data, int group,
                                                      int id) {
  if (id == -1)
    return;
  {
    for (int i = 0; i < 91; ++i) {
      u16 entry = ((Slots *)data)->primary[group][i];
      if (entry == 0xe000)
        ((Slots *)data)->primary[group][i] = ((u16)((id & 255) + 1));
    }
  }
}
