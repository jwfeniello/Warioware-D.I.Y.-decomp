/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateBackgroundOperation main_02025da4_usa_UpdateBackgroundOperation
#define SetConnectionState target_020239dc
#define MemClearWrapper target_02020b8c
#define StartNetworkRequestIfReadyC target_020258d0
#define StartNetworkTransfer target_02025bb8
#define FinishPendingOperation target_02020ce8
#define MarkOperationStarted target_02020d9c
#define FinishBackgroundOperation target_02020c98
#define FinishPendingOperationChecked target_02020d3c
/* NAMES END */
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
void target_0224a9f4(), MemClearWrapper(int);
int target_0224aa14(), target_0224aa34(), target_0224a99c(),
    target_0224a894(void *, void *);
void StartNetworkRequestIfReadyC(State *, int, int, Task *, int),
    StartNetworkTransfer(State *, int, int, int), SetConnectionState(State *, int, int);
void FinishPendingOperation(Phase *), MarkOperationStarted(Phase *),
    FinishBackgroundOperation(Phase *), FinishPendingOperationChecked(Phase *);
}

extern "C" void UpdateBackgroundOperation(State *s) {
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
        StartNetworkRequestIfReadyC(s, s->a, s->b, &s->task, 1);
        if (s->operation)
          return;
      }
      break;
    case 3:
      if (!s->complete)
        s->failed = 1;
      if (!s->failed)
        StartNetworkTransfer(s, s->arg, s->x, s->y);
      break;
    default:
      MemClearWrapper(7670);
      break;
    }
  }
  if (!phase->enabled && phase->pending) {
    if (target_0224a99c())
      SetConnectionState(s, 4, 7692);
    FinishPendingOperation(phase);
    MarkOperationStarted(phase);
  }
  if (phase->enabled && phase->ready && s->logged && !s->waiting &&
      s->next == 3) {
    if (!target_0224a894(s->account, s->context)) {
      FinishBackgroundOperation(phase);
      FinishPendingOperationChecked(phase);
    } else
      SetConnectionState(s, 4, 7717);
  }
}
