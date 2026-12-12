/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelState main_0201ef74_usa_RequestChannelState
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

extern "C" void RequestChannelState(u8 *s, int request) {
  InterruptGuard irq;
  int allow = 0;
  int current = *(int *)(s + 0x23c8), next;
  if (current == 1 || *(int *)(s + 0x23cc) == 1)
    return;
  if (!current && !*(int *)(s + 0x23cc))
    allow = 1;
  else if (request == 1)
    allow = 1;
  if (allow) {
    *(int *)(s + 0x23c8) = request;
    s[0x23d0] = 1;
  }
}
