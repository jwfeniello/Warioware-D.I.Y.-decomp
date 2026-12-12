/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasShopRecordInGroup ov002_021ec6f4_usa_HasShopRecordInGroup
#define gSaveManager target_021a2d24
#define GetItemStatus target_0202a48c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[];
int GetItemStatus(u8 *, int, int);
}

extern "C" int HasShopRecordInGroup(void *, int kind,
                                                       int check, int group,
                                                       u8 *data) {
  if (!data)
    data = gSaveManager;
  if (!check)
    return 1;
  int begin = group * 18;
  for (int i = 0; i < 18; i++) {
    if (GetItemStatus(data, kind, begin + i))
      return 1;
  }
  return 0;
}
