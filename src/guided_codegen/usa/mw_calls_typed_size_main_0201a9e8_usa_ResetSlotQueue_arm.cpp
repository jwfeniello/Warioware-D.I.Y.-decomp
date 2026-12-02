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

extern "C" void main_0201a9e8_usa_ResetSlotQueue(Queue *s) {
  InterruptGuard irq;
  s->head = 0;
  s->tail = s->size;
}
