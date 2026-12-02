struct Worker {
  char pad[0x3110];
  unsigned char busy, ready, quit;
};
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_02021090(Worker *);
void target_02093424(int);
}
struct Guard {
  unsigned irq;
  Guard() : irq(target_02094b6c()) {}
  ~Guard() { target_02094b80(irq); }
};

extern "C" void main_02026130_usa_RunBackgroundWorker(Worker *s) {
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
    target_02021090(s);
    {
      Guard lock;
      s->busy = 0;
      s->ready = 1;
    }
    target_02093424(0);
  }
}
