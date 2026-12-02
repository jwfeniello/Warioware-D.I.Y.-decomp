typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
}
extern "C" int target_0201e4a8(u8 *);
extern "C" int target_0201e46c(u8 *);
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

extern "C" void main_0201ebe0_usa_UpdateChannelPendingFlag(u8 *s) {
  {
    InterruptGuard irq;
    int value = target_0201e4a8(s);
    if (!value)
      value = target_0201e46c(s);
    s[0x23bf] = value;
  }
}
