/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuEntryTextTables ov002_021eb9d4_usa_RefreshMenuEntryTextTables
#define CopyMenuRecordText target_021ebb80
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  u8 data[48];
};
struct Row {
  Entry entries[10];
};
extern "C" int CopyMenuRecordText(u8 *, Entry *, int, int);

extern "C" int RefreshMenuEntryTextTables(u8 *scene) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 10; j++) {
      if (CopyMenuRecordText(scene, &((Row *)(scene + 0x2dd74))[i].entries[j], 0,
                          0))
        return 1;
      if (CopyMenuRecordText(scene, &((Row *)(scene + 0x2e314))[i].entries[j], 0,
                          1))
        return 1;
    }
  }
  return 0;
}
