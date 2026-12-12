/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LatchChannelFlag main_0201f020_usa_LatchChannelFlag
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

extern "C" void LatchChannelFlag(u8 *s) {
  {
    InterruptGuard irq;
    s[0x17c8] = s[0x17c9];
  }
}
