/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunQueuedStateTransitions main_02023280_usa_RunQueuedStateTransitions
#define LookupMappedPair target_02023050
#define MemClearWrapper target_02020b8c
#define QueueStateReset target_020234d8
#define CommitQueuedStateTransitions target_02023464
#define UpdateStateBusyFlag target_020262cc
/* NAMES END */
class State;
typedef int (State::*Callback)();
struct Action {
  int state;
  Callback call;
};
struct Actions {
  Action list[2];
};
class State {
public:
  char pad[0xf1c];
  int current;
  volatile int queue[16];
  unsigned char waiting, rest[4], flag;
};
extern "C" {
extern Actions target_020b79b8;
Callback LookupMappedPair(State *, int, int);
void MemClearWrapper(int), QueueStateReset(State *, int, int),
    CommitQueuedStateTransitions(State *), UpdateStateBusyFlag(State *);
}

extern "C" void RunQueuedStateTransitions(State *s) {
  Actions actions = target_020b79b8;
  int stop = 0;
  while (!s->waiting && s->queue[0] != 3) {
    stop = 0;
    Callback cb = LookupMappedPair(s, s->current, s->queue[0]);
    if (!cb)
      MemClearWrapper(3680);
    if (cb) {
      s->flag = 0;
      stop = (s->*cb)();
    }
    s->waiting = stop == 1;
    stop = stop == 2;
    if (!s->waiting) {
      QueueStateReset(s, stop, 3);
      CommitQueuedStateTransitions(s);
    }
    if (stop)
      break;
  }
  if (!stop && !s->waiting) {
    for (unsigned i = 0; i < 2; ++i) {
      unsigned off = i * sizeof(Action);
      if (s->current == actions.list[i].state) {
        (s->*(*(Callback *)((char *)&actions + off + 4)))();
        break;
      }
    }
  }
  UpdateStateBusyFlag(s);
}