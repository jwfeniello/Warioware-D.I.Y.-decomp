typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 target_01ffe200[], target_021a2d24[];
int target_021f2ab0(u8 *), target_021f2bf8(u8 *), target_021f2b58(u8 *),
    target_021f2a8c(int, int, int), target_01ff80b4(u8 *, int, int),
    target_02028c68(u8 *);
void target_021f2a70(s8 *, int, int);
}
static inline int weighted(int value, int weight) {
  return ((long long)value * weight + 2048) >> 12;
}

extern "C" void ov029_021f2800_usa_CalculateRecordRating(u8 *record) {
  u8 *rng = target_01ffe200;
  u8 *data = target_021a2d24;
  int first = target_021f2ab0(record), second = target_021f2bf8(record),
      third = target_021f2b58(record);
  *(unsigned short *)(record + 236) = target_021f2a8c(first, second, third);
  s8 rank = (weighted(second, 16384) +
             (weighted(first, 32768) + weighted(third, 36864))) >>
            12;
  target_021f2a70(&rank, 0, 19);
  if (rank == 19) {
    s8 roll = target_01ff80b4(rng, 0, 4);
    if (roll == 0 && target_02028c68(data) >= 80)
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
    s8 roll = target_01ff80b4(rng, 0, 2);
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
    s8 roll = target_01ff80b4(rng, 0, 2);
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
    rank += (s8)target_01ff80b4(rng, -1, 1);
  if (rank <= 17 && target_02028c68(data) >= 60)
    rank++;
  target_021f2a70(&rank, 0, 19);
  *(unsigned short *)(record + 234) = rank;
}
