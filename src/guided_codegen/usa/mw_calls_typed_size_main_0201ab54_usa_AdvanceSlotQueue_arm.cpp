struct Queue {
  char pad[24];
  unsigned size, gap, head, tail;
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

extern "C" void main_0201ab54_usa_AdvanceSlotQueue(Queue *s) {
  InterruptGuard irq;
  if (s->tail < s->size) {
    ++s->tail;
    if (s->tail == s->size)
      s->tail = 0;
    if (s->tail == s->head)
      s->tail = s->size;
  }
}
