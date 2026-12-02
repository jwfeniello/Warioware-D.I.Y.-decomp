typedef unsigned U;
typedef unsigned char u8;
struct Pool {
  U pad[2], size, limit, block, count, multiplier, capacity, gap[4], ready,
      gap1;
  u8 *out;
  U outSize, gap2;
  u8 *data;
};
extern "C" {
void target_0201856c(int);
U target_02018a0c(Pool *), target_020189dc(Pool *, U),
    target_02018d64(Pool *, U);
void target_02018b30(Pool *, U);
int target_02018ba0(Pool *, U);
void target_020956d8(void *, void *, U);
}
static inline const U &smaller(const U &a, const U &b) { return a < b ? a : b; }

extern "C" void main_02018c8c_usa_WriteIndexedBlock(Pool *s, u8 *data, U size,
                                                    U id) {
  if (target_02018ba0(s, id)) {
    U index = target_02018d64(s, s->capacity * s->multiplier + id);
    U count = smaller(s->outSize - index, size);
    if (!count)
      target_0201856c(829);
    target_020956d8(data, s->out + index, count);
    if (s->count >= s->capacity)
      target_0201856c(834);
    ++s->count;
    target_02018b30(s, target_02018d64(s, target_02018a0c(s)));
  }
}
