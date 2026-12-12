/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadChannelStateFlag main_0201ef4c_usa_ReadChannelStateFlag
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

extern "C" int ReadChannelStateFlag(u8 *s) {
  int result;
  {
    InterruptGuard irq;
    result = s[0x23c1];
  }
  return result;
}
