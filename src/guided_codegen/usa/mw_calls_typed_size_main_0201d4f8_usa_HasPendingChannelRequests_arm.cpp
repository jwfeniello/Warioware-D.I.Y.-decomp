/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasPendingChannelRequests main_0201d4f8_usa_HasPendingChannelRequests
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
struct Manager {
  char pad[0x1630];
  unsigned pending;
};
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(previous); }
};

extern "C" int HasPendingChannelRequests(Manager *s) {
  InterruptGuard irq;
  return s->pending != 0;
}
