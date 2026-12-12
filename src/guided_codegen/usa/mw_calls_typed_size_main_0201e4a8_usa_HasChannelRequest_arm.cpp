/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasChannelRequest main_0201e4a8_usa_HasChannelRequest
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

extern "C" int HasChannelRequest(u8 *s) {
  int result;
  {
    InterruptGuard irq;
    result = *(int *)(s + 0x23c8) != 0;
  }
  return result;
}
