/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSlotQueue main_0201ab54_usa_AdvanceSlotQueue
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

extern "C" void AdvanceSlotQueue(Queue *s) {
  InterruptGuard irq;
  if (s->tail < s->size) {
    ++s->tail;
    if (s->tail == s->size)
      s->tail = 0;
    if (s->tail == s->head)
      s->tail = s->size;
  }
}
