typedef unsigned char u8;
struct Entry {
  u8 data[48];
};
struct Row {
  Entry entries[10];
};
extern "C" int target_021ebb80(u8 *, Entry *, int, int);

extern "C" int ov002_021eb9d4_usa_RefreshMenuEntryTextTables(u8 *scene) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 10; j++) {
      if (target_021ebb80(scene, &((Row *)(scene + 0x2dd74))[i].entries[j], 0,
                          0))
        return 1;
      if (target_021ebb80(scene, &((Row *)(scene + 0x2e314))[i].entries[j], 0,
                          1))
        return 1;
    }
  }
  return 0;
}
