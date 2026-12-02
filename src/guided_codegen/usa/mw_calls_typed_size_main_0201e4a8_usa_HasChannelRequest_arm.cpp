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

extern "C" int main_0201e4a8_usa_HasChannelRequest(u8 *s) {
  int result;
  {
    InterruptGuard irq;
    result = *(int *)(s + 0x23c8) != 0;
  }
  return result;
}
