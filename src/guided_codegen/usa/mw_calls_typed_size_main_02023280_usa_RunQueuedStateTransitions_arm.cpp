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
Callback target_02023050(State *, int, int);
void target_02020b8c(int), target_020234d8(State *, int, int),
    target_02023464(State *), target_020262cc(State *);
}

extern "C" void main_02023280_usa_RunQueuedStateTransitions(State *s) {
  Actions actions = target_020b79b8;
  int stop = 0;
  while (!s->waiting && s->queue[0] != 3) {
    stop = 0;
    Callback cb = target_02023050(s, s->current, s->queue[0]);
    if (!cb)
      target_02020b8c(3680);
    if (cb) {
      s->flag = 0;
      stop = (s->*cb)();
    }
    s->waiting = stop == 1;
    stop = stop == 2;
    if (!s->waiting) {
      target_020234d8(s, stop, 3);
      target_02023464(s);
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
  target_020262cc(s);
}