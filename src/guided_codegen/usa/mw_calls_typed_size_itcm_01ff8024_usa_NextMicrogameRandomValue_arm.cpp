typedef unsigned u32;
typedef unsigned long long u64;
struct RandomState {
  u64 state, multiplier, increment;
  u32 *sequence;
  int count, index;
};

extern "C" u32 itcm_01ff8024_usa_NextMicrogameRandomValue(RandomState *r) {
  if (r->sequence) {
    u32 value = r->sequence[r->index];
    ++r->index;
    r->index %= r->count;
    return value;
  }
  r->state = r->multiplier * r->state + r->increment;
  return (u32)(r->state >> 32);
}
