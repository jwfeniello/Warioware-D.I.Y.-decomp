typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

extern "C" void main_0201f020_usa_LatchChannelFlag(u8 *s) {
  {
    InterruptGuard irq;
    s[0x17c8] = s[0x17c9];
  }
}
