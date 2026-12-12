/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePendingOperation main_02025334_usa_UpdatePendingOperation
#define MemClearWrapper target_02020b8c
#define SetPendingFlagFC6 target_02025320
#define MarkOperationStarted target_02020d9c
#define SetOperationBusyFlag target_020256ac
#define FinishPendingOperation target_02020ce8
#define ClearPendingOperationFlag target_020256e0
#define FinishPendingOperationChecked target_02020d3c
#define BeginPendingOperation target_02025620
#define FinishBackgroundOperation target_02020c98
#define ClearPendingOperationFlag_02025678 target_02025678
#define SetWorkerBusyFlagChecked target_020257b8
#define ClearTransferState target_0202570c
#define GetLastConnectionState target_0202324c
/* NAMES END */
typedef unsigned char u8;
typedef void (*Callback)();
struct Phase {
  u8 enabled, opening, pending, closing, ready;
};
struct State {
  u8 pad[104];
  void *a;
  void *b;
  char gap[0xf20 - 0x70];
  int next;
  char gap2[60];
  u8 waiting, pad2[10], active;
  char gap3[24];
  int error;
  char gap4[57];
  Phase phase;
  u8 stalled, failed;
  char gap5[4];
  int previous, current;
  char gap6[8];
  u8 done, busy, finished, pad3;
  int operation, result;
  u8 ending, ended;
};
extern "C" {
void MemClearWrapper(int), MarkOperationStarted(Phase *), SetOperationBusyFlag(State *),
    FinishPendingOperation(Phase *), ClearPendingOperationFlag(State *),
    FinishPendingOperationChecked(Phase *), SetPendingFlagFC6(State *),
    BeginPendingOperation(State *), FinishBackgroundOperation(Phase *),
    ClearPendingOperationFlag_02025678(State *), SetWorkerBusyFlagChecked(), ClearTransferState();
int target_02216b3c(Callback), GetLastConnectionState(State *),
    target_02216a24(Callback, void *, void *);
}

extern "C" void UpdatePendingOperation(State *s) {
  Phase *p = &s->phase;
  if (s->error)
    s->phase.enabled = 0;
  if (p->closing) {
    if (!s->ending)
      MemClearWrapper(6866);
    if (!s->ended)
      return;
    s->ending = 0;
    s->ended = 0;
    MarkOperationStarted(p);
    s->stalled = 0;
    s->active = 0;
  }
  if ((s->stalled || (!p->enabled && p->pending)) && !s->busy) {
    if (p->pending) {
      if (s->ending)
        MemClearWrapper(6890);
      SetOperationBusyFlag(s);
      if (target_02216b3c(SetWorkerBusyFlagChecked))
        FinishPendingOperation(p);
      else
        ClearPendingOperationFlag(s);
    }
    if (p->ready)
      s->stalled = 0;
    if (s->stalled || (!p->enabled && p->pending) || p->closing)
      return;
  }
  if (p->closing)
    MemClearWrapper(6924);
  if (s->busy) {
    if (!s->finished)
      return;
    s->busy = 0;
    s->finished = 0;
    int special = s->result == 6, bad = 0;
    if (s->result && !special)
      bad = 1;
    switch (s->operation) {
    case 0:
      if (!p->opening)
        MemClearWrapper(6954);
      if (p->opening) {
        FinishPendingOperationChecked(p);
        if (special)
          SetPendingFlagFC6(s);
      }
      break;
    case 1:
      if (!special && !bad)
        s->previous = s->current;
      break;
    case 2:
      if (!special && !bad)
        s->done = 1;
      break;
    case 3:
      if (!special && !bad) {
      }
      break;
    default:
      MemClearWrapper(7008);
      break;
    }
    if (bad) {
      SetPendingFlagFC6(s);
      s->failed = 1;
    }
  }
  if (p->enabled && p->ready && GetLastConnectionState(s) && !s->waiting &&
      s->next == 3 && !s->failed) {
    if (!s->a)
      MemClearWrapper(7036);
    if (!s->b)
      MemClearWrapper(7037);
    BeginPendingOperation(s);
    if (target_02216a24(ClearTransferState, s->a, s->b)) {
      s->active = 1;
      FinishBackgroundOperation(p);
    } else
      ClearPendingOperationFlag_02025678(s);
  }
}
