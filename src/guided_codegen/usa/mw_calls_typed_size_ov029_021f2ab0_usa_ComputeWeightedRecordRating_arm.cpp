typedef unsigned char u8;
extern "C" {
int target_02031c24(u8 *, int), target_02031ca4(u8 *), target_02031d24(u8 *),
    target_0208f6d8(int, int);
}

extern "C" int ov029_021f2ab0_usa_ComputeWeightedRecordRating(u8 *record) {
  int a = target_02031c24(record, 0);
  int b = target_02031c24(record, 1);
  int d = target_02031c24(record, 3);
  int c = target_02031c24(record, 2);
  int total = a + (c * 3 + d * 4 + b * 2);
  if (total > 130)
    total = 130;
  int weight = target_0208f6d8(total, 130);
  unsigned ticks = *(unsigned *)(record + 0xea6c);
  int limited = ticks < 648000 ? ticks : 648000;
  if (limited > 648000)
    limited = 648000;
  int elapsed = target_0208f6d8(limited, 648000);
  return ((long long)elapsed * weight + 2048) >> 12;
}
