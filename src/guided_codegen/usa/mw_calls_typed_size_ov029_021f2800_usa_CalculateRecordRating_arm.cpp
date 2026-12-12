/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CalculateRecordRating ov029_021f2800_usa_CalculateRecordRating
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define CountUsedRecordSlots target_02028c68
#define ClampS8_021f2a70 target_021f2a70
#define gRandom target_01ffe200
#define gSaveManager target_021a2d24
#define ComputeWeightedRecordRating target_021f2ab0
#define SetRatingMeterProgress target_021f2bf8
#define ComputeCombinedRecordRating target_021f2b58
#define IndexOfHighestRating target_021f2a8c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 gRandom[], gSaveManager[];
int ComputeWeightedRecordRating(u8 *), SetRatingMeterProgress(u8 *), ComputeCombinedRecordRating(u8 *),
    IndexOfHighestRating(int, int, int), RandomRangeInclusive_01ff80b4(u8 *, int, int),
    CountUsedRecordSlots(u8 *);
void ClampS8_021f2a70(s8 *, int, int);
}
static inline int weighted(int value, int weight) {
  return ((long long)value * weight + 2048) >> 12;
}

extern "C" void CalculateRecordRating(u8 *record) {
  u8 *rng = gRandom;
  u8 *data = gSaveManager;
  int first = ComputeWeightedRecordRating(record), second = SetRatingMeterProgress(record),
      third = ComputeCombinedRecordRating(record);
  *(unsigned short *)(record + 236) = IndexOfHighestRating(first, second, third);
  s8 rank = (weighted(second, 16384) +
             (weighted(first, 32768) + weighted(third, 36864))) >>
            12;
  ClampS8_021f2a70(&rank, 0, 19);
  if (rank == 19) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 4);
    if (roll == 0 && CountUsedRecordSlots(data) >= 80)
      rank = 19;
    else if (roll == 1)
      rank = 18;
    else if (roll == 2)
      rank = 16;
    else if (roll == 3)
      rank = 14;
    else if (roll == 4)
      rank = 12;
    else
      rank = 10;
  } else if (rank == 18) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 2);
    switch (roll) {
    case 0:
      rank = 18;
      break;
    case 1:
      rank = 17;
      break;
    case 2:
      rank = 16;
      break;
    }
  } else if (rank >= 11 && rank <= 17) {
    s8 roll = RandomRangeInclusive_01ff80b4(rng, 0, 2);
    switch (roll) {
    case 0:
      roll = 1;
      break;
    case 1:
      roll = 0;
      break;
    case 2:
      roll = -3;
      break;
    }
    rank += roll;
  } else if (rank >= 0 && rank <= 10)
    rank += (s8)RandomRangeInclusive_01ff80b4(rng, -1, 1);
  if (rank <= 17 && CountUsedRecordSlots(data) >= 60)
    rank++;
  ClampS8_021f2a70(&rank, 0, 19);
  *(unsigned short *)(record + 234) = rank;
}
