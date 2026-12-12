/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestWorkerUpdate main_02020fe4_usa_RequestWorkerUpdate
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemClearWrapper target_02020b8c
#define UpdateNetworkWorkerRequest target_020225b4
#define WakeThreadLocked target_020934dc
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int DisableIrq();
void SetIrqDisableBit(int), MemCopyWrapper(int), MemClearWrapper(int),
    UpdateNetworkWorkerRequest(u8 *), WakeThreadLocked(u8 *);
}
struct InterruptGuard {
  int saved;
  InterruptGuard() : saved(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(saved); }
};

extern "C" void RequestWorkerUpdate(u8 *state) {
  if (!state[0] && state[0x3110])
    MemClearWrapper(750);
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
    UpdateNetworkWorkerRequest(state);
  {
    InterruptGuard guard;
    state[0x3110] = 1;
  }
  if (stopped)
    WakeThreadLocked(state + 0x1050);
}
