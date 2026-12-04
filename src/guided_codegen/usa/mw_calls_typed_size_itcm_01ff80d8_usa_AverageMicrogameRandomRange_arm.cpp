struct RandomState;
typedef long long s64;
extern "C" unsigned target_01ff8024(RandomState *);

extern "C" int itcm_01ff80d8_usa_AverageMicrogameRandomRange(RandomState *r,
                                                             int lo, int hi,
                                                             int count) {
  s64 sum = 0;
  for (int i = 0; i < count; ++i) {
    int sample = lo + (int)(target_01ff8024(r) % (hi - lo + 1));
    sum += sample;
  }
  return sum / count;
}
