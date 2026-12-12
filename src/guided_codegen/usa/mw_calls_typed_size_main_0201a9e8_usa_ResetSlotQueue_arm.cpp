/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSlotQueue main_0201a9e8_usa_ResetSlotQueue
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
struct Queue {
  char pad[24];
  unsigned size, gap, head, tail;
};
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
}
struct InterruptGuard {
  unsigned previous;
  InterruptGuard() : previous(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(previous); }
};

extern "C" void ResetSlotQueue(Queue *s) {
  InterruptGuard irq;
  s->head = 0;
  s->tail = s->size;
}
