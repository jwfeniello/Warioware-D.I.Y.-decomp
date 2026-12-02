typedef unsigned char u8;
typedef void (*Callback)();
struct Stage {
  u8 active, done, pad[2];
  int status;
};
struct State {
  char a[36];
  int arg1, arg2, arg3;
  char login[72];
  void *context;
  void *entries;
  char b[12];
  unsigned count;
  char c[0xf68 - 0x90];
  u8 started, logged, complete, unused[3], refresh;
  char d[0xf84 - 0xf6f];
  int error;
  char e[0x1040 - 0xf88];
  Stage first, second;
};
extern "C" {
void target_02020b8c(int), target_022171ec(),
    target_020239dc(State *, int, int), target_020248b0(State *),
    target_02024900(State *), target_02023524(State *, int);
int target_02215a14(int), target_0202359c(State *, int, int);
void target_02216f68(void *, void *, int, int, int, int, int, void *, unsigned);
int target_022175dc(void *, int, Callback, State *),
    target_022176e4(int, Callback, State *, Callback, State *, Callback,
                    State *);
void target_02219060(Callback, State *), target_0202453c(), target_02024700(),
    target_02024664(), target_020245a0(), target_02024660();
}

extern "C" void main_020240dc_usa_UpdateConnectionStages(State *s) {
  int start;
  int stop;
  int complete;
  int retry;
  int second;
  start = !s->started;
  second = 0;
  if (s->logged && !s->complete)
    second = 1;
  stop = 0;
  retry = 0;
  complete = s->complete;
  if (s->first.active) {
    if (s->first.done) {
      s->first.active = 0;
      s->first.done = 0;
      if (!s->first.status)
        s->logged = 1;
      else {
        s->started = 0;
        if (!target_02215a14(0))
          target_02020b8c(5280);
      }
    } else if (s->error && target_02215a14(0)) {
      s->first.active = 0;
      s->first.done = 0;
      if (!target_02215a14(0))
        target_02020b8c(5296);
    }
    return;
  }
  if (s->second.active) {
    if (s->second.done) {
      s->second.active = 0;
      s->second.done = 0;
      if (!s->second.status)
        s->complete = 1;
      else if (!target_02215a14(0))
        target_02020b8c(5329);
    } else if (s->error)
      s->second.active = 0;
    return;
  }
  if (!complete) {
    switch (target_0202359c(s, 1, 1)) {
    case 1:
      stop = 1;
      break;
    case 2:
      return;
    case 3:
      retry = 1;
      break;
    }
    if (retry && !s->logged)
      s->started = 0;
  }
  if (s->first.active)
    target_02020b8c(5393);
  if (start && !complete && !stop) {
    target_022171ec();
    target_02216f68((char *)s + 0x10c, s->context, s->arg1, s->arg2, s->arg3, 0,
                    0, s->entries, s->count);
    s->first.active = 1;
    if (!target_022175dc(s->login, 0, target_0202453c, s)) {
      s->first.active = 0;
      target_022171ec();
      if (!target_02215a14(0))
        target_020239dc(s, 4, 5510);
    } else
      s->started = 1;
  }
  if (s->second.active)
    target_02020b8c(5534);
  if (second && !complete && !stop) {
    s->complete = 0;
    s->second.active = 1;
    target_02219060(target_02024700, s);
    if (!target_022176e4(0, target_020245a0, s, target_02024660, s,
                         target_02024664, s)) {
      s->second.active = 0;
      if (!target_02215a14(0))
        target_020239dc(s, 4, 5564);
    }
  }
  if (complete || stop) {
    if (stop) {
      s->logged = 0;
      s->started = 0;
      s->complete = 0;
      target_022171ec();
    } else if (s->refresh) {
      target_020248b0(s);
      target_02024900(s);
      s->refresh = 0;
    }
    target_02023524(s, stop);
  }
}
