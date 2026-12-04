typedef unsigned char u8;
extern "C" {
int target_02094b6c();
void target_02094b80(int), target_0201856c(int), target_02020b8c(int),
    target_020225b4(u8 *), target_020934dc(u8 *);
}
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(saved); }
};

extern "C" void main_02020fe4_usa_RequestWorkerUpdate(u8 *state) {
  if (!state[0] && state[0x3110])
    target_02020b8c(750);
  if (!state[0] || state[1])
    return;
  int pending, stopped;
  {
    InterruptGuard guard;
    pending = state[0x3110];
    stopped = state[0x3111];
  }
  ++*(unsigned *)(state + 0xf70);
  if (!pending)
    target_020225b4(state);
  {
    InterruptGuard guard;
    state[0x3110] = 1;
  }
  if (stopped)
    target_020934dc(state + 0x1050);
}
