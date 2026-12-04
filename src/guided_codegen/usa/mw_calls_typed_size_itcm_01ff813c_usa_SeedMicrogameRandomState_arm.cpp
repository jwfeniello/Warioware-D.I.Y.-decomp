typedef unsigned u32;
typedef unsigned long long u64;
struct RandomState {
  u64 state, multiplier, increment;
  u32 *sequence;
  int count, index;
};

extern "C" void itcm_01ff813c_usa_SeedMicrogameRandomState(RandomState *r,
                                                           u32 seed) {
  r->state = seed;
  r->multiplier = 0x5d588b656c078965ULL;
  r->increment = 0x269ec3ULL;
}
