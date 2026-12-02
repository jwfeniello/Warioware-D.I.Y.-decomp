struct Pair {
  int first, second;
};
struct State {
  char pad[128];
  unsigned *values;
  int gap[2];
  unsigned count;
  char rest[0x1040 - 0x90];
  unsigned char flagA, activeA, padA[2];
  int valueA;
  unsigned char flagB, activeB, padB[2];
  int valueB;
};
extern "C" {
extern Pair target_020c0b28;
void target_02020b8c(int);
void target_020230f0(State *, Pair);
}

extern "C" int main_02024048_usa_ResetStateIndexTable(State *s) {
  if (s->flagA)
    target_02020b8c(5197);
  s->activeA = 0;
  s->valueA = 0;
  if (s->flagB)
    target_02020b8c(5201);
  s->activeB = 0;
  s->valueB = 0;
  for (unsigned i = 0; i < s->count; ++i)
    s->values[i] = i;
  target_020230f0(s, target_020c0b28);
  return 1;
}
