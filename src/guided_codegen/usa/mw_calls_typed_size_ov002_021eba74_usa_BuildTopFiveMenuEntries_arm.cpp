typedef unsigned char u8;
struct Entry {
  signed char bank, index;
  unsigned short score;
  char text[44];
};
extern "C" {
extern u8 target_021a2d24[];
void target_021ebd1c(), target_021ebdd8(), target_021ebe98();
Entry *target_02002730(int, int);
unsigned target_021ebc28(u8 *, u8 *, Entry *, int, void (*)(), void (*)());
void target_020ab0b0(Entry *, unsigned, int, void (*)()),
    target_021eb97c(Entry *, Entry *), target_0200274c(Entry *);
}

extern "C" void
ov002_021eba74_usa_BuildTopFiveMenuEntries(u8 *scene, int category, u8 *data) {
  if (category)
    return;
  if (!data)
    data = target_021a2d24;
  Entry *entries = target_02002730(0x21c0, 0);
  for (int i = 0; i < 5; i++)
    *(signed char *)(scene + i * 48 + 0x2dc85) = -1;
  unsigned count = target_021ebc28(scene, data, entries, category,
                                   target_021ebd1c, target_021ebdd8);
  target_020ab0b0(entries, count, 48, target_021ebe98);
  for (int i = 0; i < count && i < 5; i++) {
    target_021eb97c((Entry *)(scene + 0x2dc84 + i * 48), entries + i);
    if (!*(unsigned short *)(scene + i * 48 + 0x2dc86))
      *(signed char *)(scene + i * 48 + 0x2dc85) = -1;
  }
  if (entries)
    target_0200274c(entries);
}
