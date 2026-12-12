/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeCombinedRecordRating ov029_021f2b58_usa_ComputeCombinedRecordRating
#define HwDivide64ThenConvert target_0208f6d8
#define SumRecordFieldAAcrossObjects target_02031ca4
#define SumRecordFieldBAcrossObjects target_02031d24
#define SumObjectAnimationBytesForGroup target_02031c24
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int SumObjectAnimationBytesForGroup(u8 *, int), SumRecordFieldAAcrossObjects(u8 *), SumRecordFieldBAcrossObjects(u8 *),
    HwDivide64ThenConvert(int, int);
}

extern "C" int ComputeCombinedRecordRating(u8 *record) {
  unsigned count = *(unsigned short *)(record + 0xea7a);
  int base = count < 800 ? count : 800;
  if (base > 800)
    base = 800;
  int first = SumRecordFieldAAcrossObjects(record);
  int sum = first + SumRecordFieldBAcrossObjects(record);
  if (sum > 270)
    sum = 270;
  int weight = HwDivide64ThenConvert(base + sum, 1070);
  unsigned ticks = *(unsigned *)(record + 0xea74);
  int limited = ticks < 648000 ? ticks : 648000;
  if (limited > 648000)
    limited = 648000;
  int elapsed = HwDivide64ThenConvert(limited, 648000);
  return ((long long)elapsed * weight + 2048) >> 12;
}
