typedef unsigned char u8;
extern "C" {
int target_02031c24(u8 *, int), target_02031ca4(u8 *), target_02031d24(u8 *),
    target_0208f6d8(int, int);
}

extern "C" int ov029_021f2b58_usa_ComputeCombinedRecordRating(u8 *record) {
  unsigned count = *(unsigned short *)(record + 0xea7a);
  int base = count < 800 ? count : 800;
  if (base > 800)
    base = 800;
  int first = target_02031ca4(record);
  int sum = first + target_02031d24(record);
  if (sum > 270)
    sum = 270;
  int weight = target_0208f6d8(base + sum, 1070);
  unsigned ticks = *(unsigned *)(record + 0xea74);
  int limited = ticks < 648000 ? ticks : 648000;
  if (limited > 648000)
    limited = 648000;
  int elapsed = target_0208f6d8(limited, 648000);
  return ((long long)elapsed * weight + 2048) >> 12;
}
