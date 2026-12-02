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
void target_02020b8c(int), target_02020d9c(Phase *), target_020256ac(State *),
    target_02020ce8(Phase *), target_020256e0(State *),
    target_02020d3c(Phase *), target_02025320(State *),
    target_02025620(State *), target_02020c98(Phase *),
    target_02025678(State *), target_020257b8(), target_0202570c();
int target_02216b3c(Callback), target_0202324c(State *),
    target_02216a24(Callback, void *, void *);
}

extern "C" void main_02025334_usa_UpdatePendingOperation(State *s) {
  Phase *p = &s->phase;
  if (s->error)
    s->phase.enabled = 0;
  if (p->closing) {
    if (!s->ending)
      target_02020b8c(6866);
    if (!s->ended)
      return;
    s->ending = 0;
    s->ended = 0;
    target_02020d9c(p);
    s->stalled = 0;
    s->active = 0;
  }
  if ((s->stalled || (!p->enabled && p->pending)) && !s->busy) {
    if (p->pending) {
      if (s->ending)
        target_02020b8c(6890);
      target_020256ac(s);
      if (target_02216b3c(target_020257b8))
        target_02020ce8(p);
      else
        target_020256e0(s);
    }
    if (p->ready)
      s->stalled = 0;
    if (s->stalled || (!p->enabled && p->pending) || p->closing)
      return;
  }
  if (p->closing)
    target_02020b8c(6924);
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
        target_02020b8c(6954);
      if (p->opening) {
        target_02020d3c(p);
        if (special)
          target_02025320(s);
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
      target_02020b8c(7008);
      break;
    }
    if (bad) {
      target_02025320(s);
      s->failed = 1;
    }
  }
  if (p->enabled && p->ready && target_0202324c(s) && !s->waiting &&
      s->next == 3 && !s->failed) {
    if (!s->a)
      target_02020b8c(7036);
    if (!s->b)
      target_02020b8c(7037);
    target_02025620(s);
    if (target_02216a24(target_0202570c, s->a, s->b)) {
      s->active = 1;
      target_02020c98(p);
    } else
      target_02025678(s);
  }
}
