/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelPendingFlag main_0201ebe0_usa_UpdateChannelPendingFlag
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define HasChannelRequest target_0201e4a8
#define HasChannelEntries target_0201e46c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
extern "C" int HasChannelRequest(u8 *);
extern "C" int HasChannelEntries(u8 *);
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

extern "C" void UpdateChannelPendingFlag(u8 *s) {
  {
    InterruptGuard irq;
    int value = HasChannelRequest(s);
    if (!value)
      value = HasChannelEntries(s);
    s[0x23bf] = value;
  }
}
