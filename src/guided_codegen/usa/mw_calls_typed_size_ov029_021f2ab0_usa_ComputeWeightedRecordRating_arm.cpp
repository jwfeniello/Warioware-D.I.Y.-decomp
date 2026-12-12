/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeWeightedRecordRating ov029_021f2ab0_usa_ComputeWeightedRecordRating
#define SumObjectAnimationBytesForGroup target_02031c24
#define HwDivide64ThenConvert target_0208f6d8
#define SumRecordFieldAAcrossObjects target_02031ca4
#define SumRecordFieldBAcrossObjects target_02031d24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int SumObjectAnimationBytesForGroup(u8 *, int), SumRecordFieldAAcrossObjects(u8 *), SumRecordFieldBAcrossObjects(u8 *),
    HwDivide64ThenConvert(int, int);
}

extern "C" int ComputeWeightedRecordRating(u8 *record) {
  int a = SumObjectAnimationBytesForGroup(record, 0);
  int b = SumObjectAnimationBytesForGroup(record, 1);
  int d = SumObjectAnimationBytesForGroup(record, 3);
  int c = SumObjectAnimationBytesForGroup(record, 2);
  int total = a + (c * 3 + d * 4 + b * 2);
  if (total > 130)
    total = 130;
  int weight = HwDivide64ThenConvert(total, 130);
  unsigned ticks = *(unsigned *)(record + 0xea6c);
  int limited = ticks < 648000 ? ticks : 648000;
  if (limited > 648000)
    limited = 648000;
  int elapsed = HwDivide64ThenConvert(limited, 648000);
  return ((long long)elapsed * weight + 2048) >> 12;
}
