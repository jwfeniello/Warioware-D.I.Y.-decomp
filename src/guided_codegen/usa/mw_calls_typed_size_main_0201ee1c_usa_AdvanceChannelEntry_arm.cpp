typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_0201eb48(u8 *), target_0201eab0(u8 *, int);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

struct State {
  char pad[0x2378];
  int current, entries[16];
};

extern "C" void main_0201ee1c_usa_AdvanceChannelEntry(u8 *s) {
  InterruptGuard irq;
  if (!s[0x23bd])
    return;
  if (!s[0x23be]) {
    State *state = (State *)s;
    state->current = state->entries[0];
    for (int i = 0; i < 15; ++i)
      state->entries[i] = state->entries[i + 1];
    state->entries[15] = 11;
    if (*(int *)(s + 0x2378) == 3 && s[0x23c2])
      target_0201eb48(s);
    if (*(int *)(s + 0x2378) == 3)
      target_0201eab0(s, 0);
  }
  s[0x23bc] = 0;
  s[0x23bd] = 0;
  s[0x23be] = 0;
}
