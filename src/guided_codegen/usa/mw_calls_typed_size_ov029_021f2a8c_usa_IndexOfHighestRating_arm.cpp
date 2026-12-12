/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IndexOfHighestRating ov029_021f2a8c_usa_IndexOfHighestRating
#define SumObjectAnimationBytesForGroup target_02031c24
#define SumRecordFieldAAcrossObjects target_02031ca4
#define SumRecordFieldBAcrossObjects target_02031d24
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int SumObjectAnimationBytesForGroup(u8 *, int), SumRecordFieldAAcrossObjects(u8 *), SumRecordFieldBAcrossObjects(u8 *),
    HwDivide64ThenConvert(int, int);
}

extern "C" int IndexOfHighestRating(int a, int b, int c) {
  int winner;
  if (c >= a) {
    if (c >= b)
      winner = 2;
    else
      winner = 1;
  } else {
    if (a >= b)
      winner = 0;
    else
      winner = 1;
  }
  return winner;
}
