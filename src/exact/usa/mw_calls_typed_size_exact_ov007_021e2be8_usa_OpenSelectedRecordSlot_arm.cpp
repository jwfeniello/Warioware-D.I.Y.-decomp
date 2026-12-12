/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedRecordSlot ov007_021e2be8_usa_OpenSelectedRecordSlot
#define gSaveManager target_021a2d24
#define OpenRecordEntry target_0202bff0
#define CloseSceneFileAndWaitDevice target_0202c1a4
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  int bank, slot;
};
struct Bank {
  int type, page, extra;
};
extern "C" {
extern u8 gSaveManager[], target_021a5d24[];
int OpenRecordEntry(void *, void *, int, int, int);
void CloseSceneFileAndWaitDevice(void *, void *);
}
struct Scene {
  u8 pad[0xf360];
  Bank banks[10];
  u8 pad2[0x11388 - 0xf360 - 120];
  Entry entries[180];
};
extern "C" int OpenSelectedRecordSlot(u8 *s, int index) {
  int page = ((Scene *)s)->entries[index].bank;
  int slot = ((Scene *)s)->entries[index].slot;
  long off = page * 12;
  int type = *(int *)(s + off + 0xf360) == 1;
  u8 *dst = target_021a5d24;
  s[0x11fb5] = 1;
  if (!OpenRecordEntry(gSaveManager, dst, 1, type,
                       *(int *)(s + 0xf364 + off) * 18 + slot))
    return 0;
  *(u8 **)(s + 0x11fb0) = dst;
  CloseSceneFileAndWaitDevice(gSaveManager, dst);
  return 1;
}
