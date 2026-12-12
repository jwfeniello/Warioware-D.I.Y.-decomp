/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunBackgroundWorker main_02026130_usa_RunBackgroundWorker
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define UpdateBackgroundConnectionState target_02021090
#define OS_SleepThread target_02093424
/* NAMES END */
struct Worker {
  char pad[0x3110];
  unsigned char busy, ready, quit;
};
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void UpdateBackgroundConnectionState(Worker *);
void OS_SleepThread(int);
}
struct Guard {
  unsigned irq;
  Guard() : irq(DisableIrq()) {}
  ~Guard() { SetIrqDisableBit(irq); }
};

extern "C" void RunBackgroundWorker(Worker *s) {
  for (;;) {
    {
      Guard lock;
      s->ready = 0;
      if (s->quit) {
        s->busy = 0;
        s->ready = 1;
        break;
      }
    }
    UpdateBackgroundConnectionState(s);
    {
      Guard lock;
      s->busy = 0;
      s->ready = 1;
    }
    OS_SleepThread(0);
  }
}
