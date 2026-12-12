/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceChannelEntry main_0201ee1c_usa_AdvanceChannelEntry
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define ResetChannelEntry target_0201eb48
#define ClearChannelPendingFlags target_0201eab0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void ResetChannelEntry(u8 *), ClearChannelPendingFlags(u8 *, int);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

struct State {
  char pad[0x2378];
  int current, entries[16];
};

extern "C" void AdvanceChannelEntry(u8 *s) {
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
      ResetChannelEntry(s);
    if (*(int *)(s + 0x2378) == 3)
      ClearChannelPendingFlags(s, 0);
  }
  s[0x23bc] = 0;
  s[0x23bd] = 0;
  s[0x23be] = 0;
}
