struct Manager {
  char pad[0x1630];
  unsigned pending;
};
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
}
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(previous); }
};

extern "C" int main_0201d4f8_usa_HasPendingChannelRequests(Manager *s) {
  InterruptGuard irq;
  return s->pending != 0;
}
