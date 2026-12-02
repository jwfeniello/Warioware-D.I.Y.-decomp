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

extern "C" int main_0201e46c_usa_HasChannelEntries(u8 *s) {
  int result;
  {
    InterruptGuard irq;
    result = s[0x23bc] != 0 || *(int *)(s + 0x237c) != 11;
  }
  return result;
}
