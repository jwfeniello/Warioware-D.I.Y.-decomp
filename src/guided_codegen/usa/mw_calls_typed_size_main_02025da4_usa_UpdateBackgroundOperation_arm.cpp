typedef unsigned char u8;
struct Phase {
  u8 enabled, opening, pending, closing, ready;
};
struct Task {
  int id, type, value;
};
struct State {
  char pad[112];
  void *account;
  int unused;
  void *context;
  char gap[0xf20 - 0x7c];
  int next;
  char gap2[60];
  u8 waiting, pad2[8], logged;
  char pad3[10];
  int tick;
  char pad4[12];
  int error;
  char gap3[0xfea - 0xf88];
  Phase phase;
  u8 align;
  int operation;
  u8 failed, unused2[3];
  int startTime;
  char gap4[12];
  int a, b, id, value;
  Task task;
  char gap5[12];
  int arg;
  u8 complete, rest[3];
  int x, y;
};
extern "C" {
void target_0224a9f4(), target_02020b8c(int);
int target_0224aa14(), target_0224aa34(), target_0224a99c(),
    target_0224a894(void *, void *);
void target_020258d0(State *, int, int, Task *, int),
    target_02025bb8(State *, int, int, int), target_020239dc(State *, int, int);
void target_02020ce8(Phase *), target_02020d9c(Phase *),
    target_02020c98(Phase *), target_02020d3c(Phase *);
}

extern "C" void main_02025da4_usa_UpdateBackgroundOperation(State *s) {
  Phase *phase = &s->phase;
  int failed = 0;
  target_0224a9f4();
  if (s->error)
    failed = 1;
  switch (target_0224aa14()) {
  case 0:
  case 1:
    break;
  case 2:
    if (!failed) {
      if (s->operation && s->tick - s->startTime >= 7200)
        failed = 1;
      else
        return;
    }
    break;
  case 3:
    failed = 1;
    break;
  default:
    break;
  }
  if (failed) {
    s->phase.enabled = 0;
    s->failed = 1;
    s->operation = 0;
  }
  if (s->operation) {
    int status = target_0224aa34();
    int old = s->failed;
    int op = s->operation;
    s->failed = (status != 1 || old);
    s->operation = 0;
    switch (op) {
    case 1:
      break;
    case 2:
      if (!s->failed) {
        s->task.id = s->id;
        s->task.type = 2;
        s->task.value = s->value;
        target_020258d0(s, s->a, s->b, &s->task, 1);
        if (s->operation)
          return;
      }
      break;
    case 3:
      if (!s->complete)
        s->failed = 1;
      if (!s->failed)
        target_02025bb8(s, s->arg, s->x, s->y);
      break;
    default:
      target_02020b8c(7670);
      break;
    }
  }
  if (!phase->enabled && phase->pending) {
    if (target_0224a99c())
      target_020239dc(s, 4, 7692);
    target_02020ce8(phase);
    target_02020d9c(phase);
  }
  if (phase->enabled && phase->ready && s->logged && !s->waiting &&
      s->next == 3) {
    if (!target_0224a894(s->account, s->context)) {
      target_02020c98(phase);
      target_02020d3c(phase);
    } else
      target_020239dc(s, 4, 7717);
  }
}
