/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearChannelEntries main_0201e908_usa_ClearChannelEntries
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

extern "C" void ClearChannelEntries(u8 *s) {
  InterruptGuard irq;
  *(int *)(s + 0x2378) = 0;
  for (int i = 0; i < 16; ++i)
    *(int *)(s + 0x237c + 4 * i) = 11;
  s[0x23bc] = 0;
  s[0x23bd] = 0;
  s[0x23be] = 0;
  s[0x23bf] = 0;
  s[0x23c0] = 0;
  s[0x23c1] = 0;
  s[0x23c2] = 0;
  s[0x23c3] = 0;
  s[0x23c4] = 0;
  s[0x23c5] = 0;
  s[0x23c6] = 0;
}
