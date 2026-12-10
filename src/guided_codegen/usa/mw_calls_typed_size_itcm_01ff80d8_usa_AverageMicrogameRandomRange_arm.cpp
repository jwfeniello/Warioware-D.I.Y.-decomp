// Averages `count` random values in [lo, hi], giving a value that tends
// towards the middle of the range.
#include "wwdiy/microgame.h"

#define NextMicrogameRandomValue target_01ff8024
extern "C" unsigned NextMicrogameRandomValue(RandomState *);

extern "C" int itcm_01ff80d8_usa_AverageMicrogameRandomRange(RandomState *r,
                                                             int lo, int hi,
                                                             int count) {
  long long sum = 0;
  for (int i = 0; i < count; ++i) {
    int sample = lo + (int)(NextMicrogameRandomValue(r) % (hi - lo + 1));
    sum += sample;
  }
  return sum / count;
}
