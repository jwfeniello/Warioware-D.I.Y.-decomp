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

static inline const U &larger(const U &a, const U &b) { return a < b ? b : a; }
static inline const U &clampAvailable(const U &room, const U &block) {
  return block < room ? block : room;
}

extern "C" int main_02018a20_usa_AppendIndexedBlock(Pool *s, u8 *data, U size) {
  if (s->count >= s->capacity)
    target_0201856c(689);
  U offset = target_020189dc(s, target_02018a0c(s));
  U amount = clampAvailable(s->size - offset, U(s->block));
  amount = smaller(size, amount);
  if (s->ready < 1)
    target_0201856c(696);
  target_020956d8(s->data + offset, data, amount);
  ++s->count;
  target_02018b30(s,
                  larger(target_020189dc(s, target_02018a0c(s)), U(s->limit)));
  return s->count - 1;
}
