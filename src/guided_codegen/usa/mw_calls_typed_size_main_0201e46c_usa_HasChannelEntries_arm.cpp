/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasChannelEntries main_0201e46c_usa_HasChannelEntries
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

extern "C" int HasChannelEntries(u8 *s) {
  int result;
  {
    InterruptGuard irq;
    result = s[0x23bc] != 0 || *(int *)(s + 0x237c) != 11;
  }
  return result;
}
