typedef unsigned char u8;
extern "C" {
extern u8 target_021a2d24[];
int target_0202a48c(u8 *, int, int);
}

extern "C" int ov002_021ec6f4_usa_HasShopRecordInGroup(void *, int kind,
                                                       int check, int group,
                                                       u8 *data) {
  if (!data)
    data = target_021a2d24;
  if (!check)
    return 1;
  int begin = group * 18;
  for (int i = 0; i < 18; i++) {
    if (target_0202a48c(data, kind, begin + i))
      return 1;
  }
  return 0;
}
